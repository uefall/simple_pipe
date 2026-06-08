#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "simple_pipe/result.hpp"
#include "simple_pipe/spec/graph_spec.hpp"
#include "simple_pipe/spec/runtime_config.hpp"

namespace simple_pipe {

struct FlowChartNodeSpec {
  std::string id;
  std::string type;
  nlohmann::json init_params;
  std::vector<std::string> upstream_ids;
};

struct FlowChartPipelineSpec {
  std::vector<FlowChartNodeSpec> nodes;
  const FlowChartNodeSpec* Find(const std::string& id) const;
};

using TopologyValidator = std::function<Result<void>(const FlowChartPipelineSpec&)>;

using DefaultsLoader = std::function<nlohmann::json(const std::string& node_type)>;

nlohmann::json LoadNodeDefaults(const std::string& defaults_dir, const std::string& node_type);

FlowChartPipelineSpec BuildFlowChartPipelineSpecFromGraph(
    const PipelineGraphSpec& graph, DefaultsLoader load_defaults = nullptr);

Result<void> ValidateFlowChartPipelineSpec(const FlowChartPipelineSpec& spec,
                                           TopologyValidator domain_rules = nullptr);

}  // namespace simple_pipe
