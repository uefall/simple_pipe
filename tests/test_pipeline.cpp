#include <atomic>
#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include "simple_pipe/pipeline/pipeline.hpp"
#include "simple_pipe/util/test_image.hpp"
#include "test_helper.hpp"

using namespace simple_pipe;
using namespace simple_pipe::test;

namespace {

int RunFrames(Pipeline& pipeline, int count, int timeout_ms = 5000) {
  std::atomic<int> received{0};
  pipeline.SetResultHandler([&](const PipelineResult&) { received.fetch_add(1); });
  if (!pipeline.Start().IsSuccess()) {
    return -1;
  }

  for (int i = 0; i < count; ++i) {
    if (!pipeline.PushImage(MakeTestImage(320, 240), i).IsSuccess()) {
      pipeline.Stop();
      return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }

  pipeline.WaitDrainOrTimeout(std::chrono::milliseconds(timeout_ms));
  pipeline.Stop();
  return received.load();
}

}  // namespace

TEST(PipelineTest, VisionGraphProducesResults) {
  Pipeline pipeline(RepoPath("configs/demo/node_defaults").string());
  ASSERT_TRUE(pipeline.BuildFromJson(GraphPath("vision_pipeline")).IsSuccess());
  EXPECT_EQ(RunFrames(pipeline, 3), 3);
}

TEST(PipelineTest, FanInGraphProducesResults) {
  Pipeline pipeline;
  ASSERT_TRUE(pipeline.BuildFromJson(GraphPath("vision_fanin")).IsSuccess());
  EXPECT_EQ(RunFrames(pipeline, 2), 2);
}

TEST(PipelineTest, PushFailsWhenNotRunning) {
  Pipeline pipeline;
  ASSERT_TRUE(pipeline.BuildFromJson(GraphPath("vision_pipeline")).IsSuccess());
  auto result = pipeline.PushImage(MakeTestImage(64, 64), 0);
  ASSERT_FALSE(result.IsSuccess());
}
