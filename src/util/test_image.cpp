#include "simple_pipe/util/test_image.hpp"

#ifdef SIMPLE_PIPE_WITH_OPENCV
#include <opencv2/core.hpp>
#endif

namespace simple_pipe {

IconicObject MakeTestImage(int width, int height, int64_t fill_value) {
#ifdef SIMPLE_PIPE_WITH_OPENCV
  auto buffer = std::make_shared<media::FrameBuffer>();
  buffer->mat = cv::Mat(height, width, CV_8UC3, cv::Scalar(static_cast<double>(fill_value),
                                                             static_cast<double>(fill_value),
                                                             static_cast<double>(fill_value)));
  return MakeImageIconic(std::move(buffer));
#else
  (void)width;
  (void)height;
  (void)fill_value;
  return MakeImageIconic(std::make_shared<media::FrameBuffer>());
#endif
}

}  // namespace simple_pipe
