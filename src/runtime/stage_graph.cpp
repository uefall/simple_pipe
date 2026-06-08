#include "simple_pipe/runtime/stage_graph.hpp"

#include <thread>

namespace simple_pipe {

namespace {

bool IsIngressType(const std::string& type) { return type == "grab_image" || type == "read_image"; }

bool IsEgressType(const std::string& type) { return type == "collect_result"; }

std::string EdgeKey(const std::string& from, const std::string& to) { return from + "->" + to; }

}  // namespace

Result<void> StageGraph::Build(const FlowChartPipelineSpec& spec, OperatorRegistry& registry) {
  stages_.clear();
  stage_map_.clear();
  edge_queues_.clear();
  ingress_id_.clear();
  egress_id_.clear();

  for (const auto& node : spec.nodes) {
    auto op = registry.Create(node.type);
    if (!op) {
      return Result<void>::failure("Unknown operator type: " + node.type);
    }
    auto stage = std::make_shared<Stage>(node.id, node.type, std::move(op), node.init_params);
    stage->SetUpstreamIds(node.upstream_ids);
    if (IsIngressType(node.type)) {
      ingress_id_ = node.id;
    }
    if (IsEgressType(node.type)) {
      egress_id_ = node.id;
    }
    stage_map_[node.id] = stage;
    stages_.push_back(stage);
  }

  if (ingress_id_.empty()) {
    return Result<void>::failure("Graph must contain exactly one ingress (grab_image | read_image)");
  }
  if (egress_id_.empty()) {
    return Result<void>::failure("Graph must contain exactly one collect_result");
  }

  for (const auto& node : spec.nodes) {
    auto downstream = stage_map_.at(node.id);
    for (const auto& upstream_id : node.upstream_ids) {
      auto key = EdgeKey(upstream_id, node.id);
      auto queue = std::make_shared<MessageQueue>();
      edge_queues_[key] = queue;
      stage_map_.at(upstream_id)->AddOutputQueue(queue);
      downstream->AddInputQueue(queue);
    }
    if (IsIngressType(node.type)) {
      auto ingress_queue = std::make_shared<MessageQueue>();
      edge_queues_["ingress->" + node.id] = ingress_queue;
      downstream->AddInputQueue(ingress_queue);
    }
  }

  if (result_handler_) {
    stage_map_.at(egress_id_)->SetResultHandler(result_handler_);
  }

  return Result<void>::success();
}

void StageGraph::SetResultHandler(ResultHandler handler) {
  result_handler_ = std::move(handler);
  if (!egress_id_.empty() && stage_map_.count(egress_id_)) {
    stage_map_.at(egress_id_)->SetResultHandler(result_handler_);
  }
}

void StageGraph::ApplyRuntimeParams(const std::unordered_map<std::string, nlohmann::json>& node_params) {
  for (const auto& [node_id, params] : node_params) {
    auto it = stage_map_.find(node_id);
    if (it != stage_map_.end()) {
      it->second->SetRuntimeParams(params);
    }
  }
}

void StageGraph::ApplyQueueLimits(const nlohmann::json& pipeline_params, DropPolicy policy) {
  int limit = 8;
  if (pipeline_params.contains("queue_limit")) {
    limit = pipeline_params["queue_limit"].get<int>();
  } else if (pipeline_params.contains("source_queue_limit")) {
    limit = pipeline_params["source_queue_limit"].get<int>();
  }
  for (auto& stage : stages_) {
    stage->SetQueueCapacity(limit, policy);
  }
}

Result<void> StageGraph::Start() {
  if (running_) {
    return Result<void>::success();
  }
  for (auto& stage : stages_) {
    stage->Start();
  }
  running_ = true;
  return Result<void>::success();
}

void StageGraph::Stop() {
  if (!running_) {
    return;
  }
  for (auto& stage : stages_) {
    stage->Stop();
  }
  running_ = false;
}

Result<void> StageGraph::PushImage(IconicObject image, int64_t frame_index) {
  if (!running_) {
    return Result<void>::failure("Pipeline is not running");
  }
  auto it = stage_map_.find(ingress_id_);
  if (it == stage_map_.end()) {
    return Result<void>::failure("Ingress stage not found");
  }

  OperatorIO io;
  io.iconic_in.push_back(std::move(image));
  io.ctx.frame_index = frame_index;
  it->second->Inject(std::move(io));
  return Result<void>::success();
}

void StageGraph::WaitDrainOrTimeout(std::chrono::milliseconds timeout) {
  std::this_thread::sleep_for(timeout);
}

}  // namespace simple_pipe
