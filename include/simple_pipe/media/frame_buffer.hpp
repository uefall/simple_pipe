#pragma once

#include <cstdint>
#include <memory>
#include <string>

#ifdef SIMPLE_PIPE_WITH_OPENCV
#include <opencv2/core.hpp>
#endif

namespace simple_pipe::media {

struct FrameBuffer {
#ifdef SIMPLE_PIPE_WITH_OPENCV
  cv::Mat mat;
#endif
  std::string uri;
  int64_t pts_us = 0;
  bool eos = false;
  int width = 0;
  int height = 0;
};

using FrameBufferPtr = std::shared_ptr<FrameBuffer>;

}  // namespace simple_pipe::media
