#include <gtest/gtest.h>

#include "simple_pipe/builder/pipeline_builder.hpp"
#include "simple_pipe/spec/graph_spec.hpp"
#include "test_helper.hpp"

using namespace simple_pipe;
using namespace simple_pipe::test;

TEST(BuilderTest, LoadVisionGraphAndValidate) {
  auto graph = LoadPipelineGraphSpecFromJson(GraphPath("vision_pipeline"));
  auto flow = BuildFlowChartPipelineSpecFromGraph(graph);
  auto result = ValidateFlowChartPipelineSpec(flow);
  ASSERT_TRUE(result.IsSuccess());
  EXPECT_EQ(flow.nodes.size(), 5u);
}

TEST(BuilderTest, RejectsMultipleIngress) {
  auto graph = LoadPipelineGraphSpecFromJson(GraphPath("vision_pipeline"));
  graph.nodes.push_back(GraphNodeSpec{"grab2", "grab_image", nlohmann::json::object()});
  auto flow = BuildFlowChartPipelineSpecFromGraph(graph);
  auto result = ValidateFlowChartPipelineSpec(flow);
  ASSERT_FALSE(result.IsSuccess());
}

TEST(BuilderTest, RejectsUnknownUpstream) {
  auto graph = LoadPipelineGraphSpecFromJson(GraphPath("vision_pipeline"));
  graph.edges.push_back(GraphEdgeSpec{"resize", {"nonexistent_upstream"}});
  auto flow = BuildFlowChartPipelineSpecFromGraph(graph);
  auto result = ValidateFlowChartPipelineSpec(flow);
  ASSERT_FALSE(result.IsSuccess());
}
