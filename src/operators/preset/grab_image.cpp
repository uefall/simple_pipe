#include "simple_pipe/operators/preset/grab_image.hpp"

namespace simple_pipe {

OperatorDescriptor GrabImageOperator::Descriptor() const {
  OperatorDescriptor desc;
  desc.name = "grab_image";
  desc.category = "Acquisition";
  ParamDesc image_out;
  image_out.name = "Image";
  image_out.kind = ParamKind::kImage;
  desc.iconic_out = {image_out};
  return desc;
}

Result<OperatorIO> GrabImageOperator::Execute(const OperatorIO& in, const nlohmann::json& /*build_params*/,
                                            const nlohmann::json& /*runtime_params*/) const {
  OperatorIO out = in.ShallowCopy();
  out.iconic_out = in.iconic_in;
  if (out.iconic_out.empty() && !in.iconic_out.empty()) {
    out.iconic_out = in.iconic_out;
  }
  return Result<OperatorIO>::success(std::move(out));
}

}  // namespace simple_pipe
