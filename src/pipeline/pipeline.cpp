#include "simple_pipe/pipeline/pipeline.hpp"

namespace simple_pipe {

Pipeline::Pipeline(std::string defaults_dir)
    : defaults_dir_(std::move(defaults_dir)), registry_(DefaultOperatorRegistry()) {}

std::string Pipeline::Version() const { return "0.3.0"; }

void Pipeline::SetResultHandler(ResultHandler handler) {
  result_handler_ = std::move(handler);
  stage_graph_.SetResultHandler(result_handler_);
}

void Pipeline::SetTopologyValidator(TopologyValidator validator) {
  topology_validator_ = std::move(validator);
}

Result<void> Pipeline::Build(const PipelineGraphSpec& graph, DefaultsLoader load_defaults) {
  DefaultsLoader loader = load_defaults;
  if (!loader && !defaults_dir_.empty()) {
    loader = [dir = defaults_dir_](const std::string& node_type) {
      return LoadNodeDefaults(dir, node_type);
    };
  }

  auto flow = BuildFlowChartPipelineSpecFromGraph(graph, loader);
  auto valid = ValidateFlowChartPipelineSpec(flow, topology_validator_);
  if (!valid.IsSuccess()) {
    return valid;
  }

  auto built = stage_graph_.Build(flow, registry_);
  if (!built.IsSuccess()) {
    return built;
  }

  graph_spec_ = graph;
  flow_spec_ = std::move(flow);
  if (result_handler_) {
    stage_graph_.SetResultHandler(result_handler_);
  }
  state_ = PipelineState::kBuilt;
  return Result<void>::success();
}

Result<void> Pipeline::BuildFromJson(const std::string& graph_path) {
  return Build(LoadPipelineGraphSpecFromJson(graph_path));
}

Result<void> Pipeline::Configure(const PipelineRuntimeConfig& runtime) {
  if (state_ == PipelineState::kUnbuilt) {
    return Result<void>::failure("Pipeline not built");
  }

  stage_graph_.ApplyQueueLimits(runtime.pipeline_params);
  stage_graph_.ApplyRuntimeParams(runtime.node_params);
  runtime_ = runtime;
  if (state_ != PipelineState::kRunning) {
    state_ = PipelineState::kConfigured;
  }
  return Result<void>::success();
}

Result<void> Pipeline::Start() {
  if (state_ == PipelineState::kRunning) {
    return Result<void>::success();
  }
  if (state_ != PipelineState::kBuilt && state_ != PipelineState::kConfigured &&
      state_ != PipelineState::kStopped) {
    return Result<void>::failure("Cannot start pipeline from current state");
  }

  auto result = stage_graph_.Start();
  if (!result.IsSuccess()) {
    return result;
  }
  state_ = PipelineState::kRunning;
  return Result<void>::success();
}

void Pipeline::Stop() {
  stage_graph_.Stop();
  state_ = PipelineState::kStopped;
}

Result<void> Pipeline::PushImage(IconicObject image, int64_t frame_index) {
  if (state_ != PipelineState::kRunning) {
    return Result<void>::failure("Pipeline is not running");
  }
  return stage_graph_.PushImage(std::move(image), frame_index);
}

void Pipeline::WaitDrainOrTimeout(std::chrono::milliseconds timeout) {
  stage_graph_.WaitDrainOrTimeout(timeout);
}

}  // namespace simple_pipe
