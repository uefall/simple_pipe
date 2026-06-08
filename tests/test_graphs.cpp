#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include "simple_pipe/pipeline/pipeline.hpp"
#include "simple_pipe/util/test_image.hpp"
#include "test_helper.hpp"

using namespace simple_pipe;
using namespace simple_pipe::test;

struct GraphCase {
  std::string name;
  int frame_count;
};

class PipelineGraphTest : public ::testing::TestWithParam<GraphCase> {};

TEST_P(PipelineGraphTest, BuildStartPushStop) {
  Pipeline pipeline(RepoPath("configs/demo/node_defaults").string());
  ASSERT_TRUE(pipeline.BuildFromJson(GraphPath(GetParam().name)).IsSuccess());

  std::atomic<int> received{0};
  pipeline.SetResultHandler([&](const PipelineResult&) { received.fetch_add(1); });
  ASSERT_TRUE(pipeline.Start().IsSuccess());

  for (int i = 0; i < GetParam().frame_count; ++i) {
    ASSERT_TRUE(pipeline.PushImage(MakeTestImage(320, 240), i).IsSuccess());
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }

  pipeline.WaitDrainOrTimeout(std::chrono::seconds(5));
  pipeline.Stop();
  EXPECT_EQ(received.load(), GetParam().frame_count);
}

INSTANTIATE_TEST_SUITE_P(
    AllDemoGraphs, PipelineGraphTest,
    ::testing::Values(GraphCase{"vision_pipeline", 3}, GraphCase{"vision_fanin", 2}),
    [](const ::testing::TestParamInfo<GraphCase>& info) { return info.param.name; });
