#include "simple_pipe/runtime/stage.hpp"

#include "simple_pipe/log/logger.hpp"
#include "simple_pipe/operators/preset/collect_result.hpp"

namespace simple_pipe {

Stage::Stage(std::string id, std::string type, std::shared_ptr<IOperator> op, nlohmann::json build_params)
    : id_(std::move(id)),
      type_(std::move(type)),
      op_(std::move(op)),
      build_params_(std::move(build_params)) {}

void Stage::SetUpstreamIds(std::vector<std::string> ids) { upstream_ids_ = std::move(ids); }

void Stage::AddInputQueue(std::shared_ptr<MessageQueue> queue) { in_queues_.push_back(std::move(queue)); }

void Stage::AddOutputQueue(std::shared_ptr<MessageQueue> queue) { out_queues_.push_back(std::move(queue)); }

void Stage::SetRuntimeParams(const nlohmann::json& runtime_params) { runtime_params_ = runtime_params; }

void Stage::SetResultHandler(ResultHandler handler) { result_handler_ = std::move(handler); }

void Stage::SetQueueCapacity(int capacity, DropPolicy policy) {
  for (auto& queue : in_queues_) {
    queue->SetCapacity(capacity, policy);
  }
}

void Stage::Start() {
  if (running_.exchange(true)) {
    return;
  }
  thread_ = std::thread([this] { RunLoop(); });
}

void Stage::Stop() {
  if (!running_.exchange(false)) {
    return;
  }
  for (auto& queue : in_queues_) {
    queue->Close();
  }
  if (thread_.joinable()) {
    thread_.join();
  }
}

void Stage::Inject(OperatorIO io) {
  if (!in_queues_.empty()) {
    in_queues_.front()->Push(std::move(io));
  }
}

std::optional<OperatorIO> Stage::CollectFanIn(OperatorIO incoming) {
  if (upstream_ids_.size() <= 1) {
    return incoming;
  }

  const std::string upstream = incoming.ctx.upstream_id.value_or("unknown");
  const int64_t frame_index = incoming.ctx.frame_index;

  std::lock_guard<std::mutex> lock(fanin_mutex_);
  auto& bucket = fanin_pending_[frame_index];
  bucket[upstream] = std::move(incoming);

  if (bucket.size() < upstream_ids_.size()) {
    return std::nullopt;
  }

  std::vector<OperatorIO> parts;
  parts.reserve(upstream_ids_.size());
  for (const auto& uid : upstream_ids_) {
    parts.push_back(bucket.at(uid));
  }
  fanin_pending_.erase(frame_index);
  return MergeFanIn(parts, upstream_ids_);
}

void Stage::Dispatch(const OperatorIO& io) {
  if (type_ == "collect_result" && result_handler_) {
    auto result = CollectResultOperator::ToPipelineResult(io);
    result_handler_(std::move(result));
  }

  OperatorIO downstream_io;
  downstream_io.iconic_in = io.iconic_out.empty() ? io.iconic_in : io.iconic_out;
  downstream_io.ctrl_in = io.ctrl_out.empty() ? io.ctrl_in : io.ctrl_out;
  downstream_io.ctx = io.ctx;
  downstream_io.tags = io.tags;

  for (auto& queue : out_queues_) {
    OperatorIO copy = downstream_io.ShallowCopy();
    copy.ctx.upstream_id = id_;
    queue->Push(std::move(copy));
  }
}

void Stage::RunLoop() {
  while (running_.load()) {
    std::optional<OperatorIO> incoming;
    for (auto& queue : in_queues_) {
      incoming = queue->Pop(std::chrono::milliseconds(50));
      if (incoming) {
        break;
      }
    }
    if (!incoming) {
      continue;
    }

    if (incoming->ctx.eos) {
      continue;
    }

    auto merged = CollectFanIn(std::move(*incoming));
    if (!merged) {
      continue;
    }

    auto result = op_->Execute(*merged, build_params_, runtime_params_);
    if (!result.IsSuccess()) {
      log::Warn(id_, result.error);
      continue;
    }

    Dispatch(*result.value);
  }
}

}  // namespace simple_pipe
