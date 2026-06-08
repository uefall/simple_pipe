#pragma once

#include <chrono>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "simple_pipe/builder/pipeline_builder.hpp"
#include "simple_pipe/data/iconic_object.hpp"
#include "simple_pipe/enums.hpp"
#include "simple_pipe/operators/operator_registry.hpp"
#include "simple_pipe/pipeline/pipeline_result.hpp"
#include "simple_pipe/result.hpp"
#include "simple_pipe/runtime/message_queue.hpp"
#include "simple_pipe/runtime/stage.hpp"

namespace simple_pipe {

class StageGraph {
 public:
  Result<void> Build(const FlowChartPipelineSpec& spec, OperatorRegistry& registry);
  void SetResultHandler(ResultHandler handler);
  void ApplyRuntimeParams(const std::unordered_map<std::string, nlohmann::json>& node_params);
  void ApplyQueueLimits(const nlohmann::json& pipeline_params, DropPolicy policy = DropPolicy::kDropNewest);

  Result<void> Start();
  void Stop();
  Result<void> PushImage(IconicObject image, int64_t frame_index);
  void WaitDrainOrTimeout(std::chrono::milliseconds timeout);

  const std::string& ingress_id() const { return ingress_id_; }
  const std::string& egress_id() const { return egress_id_; }

 private:
  std::vector<std::shared_ptr<Stage>> stages_;
  std::unordered_map<std::string, std::shared_ptr<Stage>> stage_map_;
  std::unordered_map<std::string, std::shared_ptr<MessageQueue>> edge_queues_;
  std::string ingress_id_;
  std::string egress_id_;
  ResultHandler result_handler_;
  bool running_ = false;
};

}  // namespace simple_pipe
