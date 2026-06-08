#pragma once

#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "simple_pipe/builder/pipeline_builder.hpp"
#include "simple_pipe/data/iconic_object.hpp"
#include "simple_pipe/enums.hpp"
#include "simple_pipe/operators/operator_registry.hpp"
#include "simple_pipe/pipeline/pipeline_result.hpp"
#include "simple_pipe/result.hpp"
#include "simple_pipe/runtime/stage_graph.hpp"
#include "simple_pipe/spec/graph_spec.hpp"
#include "simple_pipe/spec/runtime_config.hpp"

namespace simple_pipe {

class Pipeline {
 public:
  explicit Pipeline(std::string defaults_dir = "");

  std::string Version() const;
  PipelineState state() const { return state_; }
  bool IsRunning() const { return state_ == PipelineState::kRunning; }

  void SetResultHandler(ResultHandler handler);
  void SetTopologyValidator(TopologyValidator validator);

  Result<void> Build(const PipelineGraphSpec& graph, DefaultsLoader load_defaults = nullptr);
  Result<void> BuildFromJson(const std::string& graph_path);
  Result<void> Configure(const PipelineRuntimeConfig& runtime);

  Result<void> Start();
  void Stop();
  Result<void> PushImage(IconicObject image, int64_t frame_index);
  void WaitDrainOrTimeout(std::chrono::milliseconds timeout);

 private:
  std::string defaults_dir_;
  TopologyValidator topology_validator_;
  OperatorRegistry& registry_;
  PipelineState state_ = PipelineState::kUnbuilt;
  std::optional<PipelineGraphSpec> graph_spec_;
  std::optional<FlowChartPipelineSpec> flow_spec_;
  std::optional<PipelineRuntimeConfig> runtime_;
  StageGraph stage_graph_;
  ResultHandler result_handler_;
};

using SimplePipeline = Pipeline;

}  // namespace simple_pipe
