#include "simple_pipe/operators/preset/resize.hpp"

#ifdef SIMPLE_PIPE_WITH_OPENCV
#include <opencv2/imgproc.hpp>
#endif

namespace simple_pipe {

namespace {

int ParamInt(const nlohmann::json& build, const nlohmann::json& runtime, const char* key, int fallback) {
  if (runtime.contains(key)) {
    return runtime[key].get<int>();
  }
  if (build.contains(key)) {
    return build[key].get<int>();
  }
  return fallback;
}

}  // namespace

OperatorDescriptor ResizeOperator::Descriptor() const {
  OperatorDescriptor desc;
  desc.name = "resize";
  desc.category = "Filter";
  ParamDesc image_in;
  image_in.name = "Image";
  image_in.kind = ParamKind::kImage;
  ParamDesc image_out;
  image_out.name = "ImageResized";
  image_out.kind = ParamKind::kImage;
  ParamDesc width;
  width.name = "Width";
  width.kind = ParamKind::kInt;
  ParamDesc height;
  height.name = "Height";
  height.kind = ParamKind::kInt;
  desc.iconic_in = {image_in};
  desc.iconic_out = {image_out};
  desc.ctrl_in = {width, height};
  return desc;
}

Result<OperatorIO> ResizeOperator::Execute(const OperatorIO& in, const nlohmann::json& build_params,
                                           const nlohmann::json& runtime_params) const {
  const int width = ParamInt(build_params, runtime_params, "width", 640);
  const int height = ParamInt(build_params, runtime_params, "height", 480);

  OperatorIO out = in.ShallowCopy();
  out.iconic_out.clear();

  for (const auto& iconic : in.iconic_in) {
    IconicObject resized = iconic;
#ifdef SIMPLE_PIPE_WITH_OPENCV
    if (iconic.buffer && !iconic.buffer->mat.empty() && width > 0 && height > 0) {
      auto buffer = std::make_shared<media::FrameBuffer>(*iconic.buffer);
      cv::resize(iconic.buffer->mat, buffer->mat, cv::Size(width, height));
      resized.buffer = std::move(buffer);
    }
#endif
    out.iconic_out.push_back(std::move(resized));
  }

  out.ctrl_out.push_back(static_cast<int64_t>(width));
  out.ctrl_out.push_back(static_cast<int64_t>(height));
  return Result<OperatorIO>::success(std::move(out));
}

}  // namespace simple_pipe
