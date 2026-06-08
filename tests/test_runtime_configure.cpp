#include <atomic>
#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include "simple_pipe/pipeline/pipeline.hpp"
#include "simple_pipe/spec/runtime_config.hpp"
#include "simple_pipe/util/test_image.hpp"
#include "test_helper.hpp"

using namespace simple_pipe;
using namespace simple_pipe::test;

TEST(RuntimeConfigureTest, PatchResizeWhileRunning) {
  Pipeline pipeline(RepoPath("configs/demo/node_defaults").string());
  ASSERT_TRUE(pipeline.BuildFromJson(GraphPath("vision_pipeline")).IsSuccess());

  std::atomic<int> received{0};
  pipeline.SetResultHandler([&](const PipelineResult&) { received.fetch_add(1); });
  ASSERT_TRUE(pipeline.Start().IsSuccess());

  nlohmann::json runtime = {
      {"node_params", {{"resize", {{"width", 160}, {"height", 120}}}}},
  };
  ASSERT_TRUE(pipeline.Configure(PipelineRuntimeConfig::FromJson(runtime)).IsSuccess());
  EXPECT_TRUE(pipeline.IsRunning());

  ASSERT_TRUE(pipeline.PushImage(MakeTestImage(640, 480), 0).IsSuccess());
  pipeline.WaitDrainOrTimeout(std::chrono::milliseconds(300));
  pipeline.Stop();
  EXPECT_GE(received.load(), 1);
}
