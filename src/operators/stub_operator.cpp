#include "simple_pipe/operators/stub_operator.hpp"

#include "simple_pipe/log/logger.hpp"

namespace simple_pipe {

namespace {

ParamDesc ImageParam(const std::string& name) {
  ParamDesc p;
  p.name = name;
  p.kind = ParamKind::kImage;
  return p;
}

}  // namespace

StubOperator::StubOperator(std::string type, OperatorDescriptor descriptor)
    : type_(std::move(type)), descriptor_(std::move(descriptor)) {
  descriptor_.is_stub = true;
}

OperatorDescriptor StubOperator::Descriptor() const { return descriptor_; }

Result<OperatorIO> StubOperator::Execute(const OperatorIO& in, const nlohmann::json& /*build_params*/,
                                         const nlohmann::json& /*runtime_params*/) const {
  if (!warned_.exchange(true)) {
    log::Warn(type_, "stub operator not implemented — passing iconic through");
  }

  OperatorIO out = in.ShallowCopy();
  out.iconic_out = in.iconic_in.empty() ? in.iconic_out : in.iconic_in;
  out.ctrl_out.push_back(std::string("stub:" + type_));
  out.ctrl_out.push_back(true);
  return Result<OperatorIO>::success(std::move(out));
}

OperatorDescriptor MakeStubDescriptor(const std::string& type, const std::string& category,
                                      const std::vector<ParamDesc>& iconic_in,
                                      const std::vector<ParamDesc>& iconic_out) {
  OperatorDescriptor desc;
  desc.name = type;
  desc.category = category;
  desc.iconic_in = iconic_in.empty() ? std::vector<ParamDesc>{ImageParam("Image")} : iconic_in;
  desc.iconic_out = iconic_out.empty() ? std::vector<ParamDesc>{ImageParam("Image")} : iconic_out;
  desc.is_stub = true;
  return desc;
}

}  // namespace simple_pipe
