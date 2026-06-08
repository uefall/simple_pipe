#include <atomic>
#include <cassert>
#include <chrono>
#include <iostream>
#include <thread>

#include "simple_pipe/data/control_tuple.hpp"
#include "simple_pipe/pipeline/pipeline.hpp"
#include "simple_pipe/spec/runtime_config.hpp"
#include "simple_pipe/util/test_image.hpp"

#ifndef SIMPLE_PIPE_SOURCE_DIR
#define SIMPLE_PIPE_SOURCE_DIR "."
#endif

int main() {
  const std::string root = SIMPLE_PIPE_SOURCE_DIR;

  // 1. 构建
  simple_pipe::Pipeline pipeline(root + "/configs/demo/node_defaults");
  if (!pipeline.BuildFromJson(root + "/configs/demo/graph/vision_pipeline.json").IsSuccess()) {
    std::cerr << "Build failed\n";
    return 1;
  }

  nlohmann::json runtime_json = {
      {"pipeline_params", {{"queue_limit", 8}}},
      {"node_params", {{"resize", {{"width", 320}, {"height", 240}}}}},
  };
  if (!pipeline.Configure(simple_pipe::PipelineRuntimeConfig::FromJson(runtime_json)).IsSuccess()) {
    std::cerr << "Configure failed\n";
    return 1;
  }

  // 验证 fan-in 图可构建
  simple_pipe::Pipeline fanin_pipeline;
  if (!fanin_pipeline.BuildFromJson(root + "/configs/demo/graph/vision_fanin.json").IsSuccess()) {
    std::cerr << "Fan-in build failed\n";
    return 1;
  }

  // 2. 注册结果回调（执行前）
  std::atomic<int> received{0};
  pipeline.SetResultHandler([&](const simple_pipe::PipelineResult& result) {
    ++received;
    std::cout << "[result] frame=" << result.frame_index << " iconic_count=" << result.iconic.size()
              << " control=" << simple_pipe::ControlTupleToJson(result.control) << '\n';
#ifdef SIMPLE_PIPE_WITH_OPENCV
    if (!result.iconic.empty() && result.iconic.front().buffer &&
        !result.iconic.front().buffer->mat.empty()) {
      std::cout << "  image_size=" << result.iconic.front().buffer->mat.cols << "x"
                << result.iconic.front().buffer->mat.rows << '\n';
    }
#endif
  });

  // 3. 执行与推帧
  if (!pipeline.Start().IsSuccess()) {
    std::cerr << "Start failed\n";
    return 1;
  }

  for (int i = 0; i < 3; ++i) {
    auto image = simple_pipe::MakeTestImage(640, 480, static_cast<int64_t>(i * 10));
    if (!pipeline.PushImage(std::move(image), i).IsSuccess()) {
      std::cerr << "PushImage failed at frame " << i << '\n';
      pipeline.Stop();
      return 1;
    }
  }

  pipeline.WaitDrainOrTimeout(std::chrono::milliseconds(500));
  pipeline.Stop();

  if (received.load() != 3) {
    std::cerr << "Expected 3 results, got " << received.load() << '\n';
    return 1;
  }

  std::cout << "Demo OK — vision_pipeline built, executed, results collected\n";
  return 0;
}
