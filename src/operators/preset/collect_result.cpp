#include "simple_pipe/operators/preset/collect_result.hpp"

namespace simple_pipe {

OperatorDescriptor CollectResultOperator::Descriptor() const {
  OperatorDescriptor desc;
  desc.name = "collect_result";
  desc.category = "Output";
  ParamDesc image_in;
  image_in.name = "Image";
  image_in.kind = ParamKind::kImage;
  ParamDesc control_in;
  control_in.name = "Control";
  control_in.kind = ParamKind::kString;
  desc.iconic_in = {image_in};
  desc.ctrl_in = {control_in};
  return desc;
}

PipelineResult CollectResultOperator::ToPipelineResult(const OperatorIO& io) {
  PipelineResult result;
  result.frame_index = io.ctx.frame_index;
  result.iconic = io.iconic_out.empty() ? io.iconic_in : io.iconic_out;
  result.control = io.ctrl_out;
  result.diagnostics = io.tags;
  return result;
}

Result<OperatorIO> CollectResultOperator::Execute(const OperatorIO& in, const nlohmann::json& /*build_params*/,
                                                  const nlohmann::json& /*runtime_params*/) const {
  OperatorIO out = in.ShallowCopy();
  out.iconic_out = in.iconic_in.empty() ? in.iconic_out : in.iconic_in;
  return Result<OperatorIO>::success(std::move(out));
}

}  // namespace simple_pipe
