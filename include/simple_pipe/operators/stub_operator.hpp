#pragma once

#include <atomic>
#include <string>

#include "simple_pipe/operators/i_operator.hpp"

namespace simple_pipe {

class StubOperator : public IOperator {
 public:
  StubOperator(std::string type, OperatorDescriptor descriptor);

  OperatorDescriptor Descriptor() const override;
  Result<OperatorIO> Execute(const OperatorIO& in, const nlohmann::json& build_params,
                               const nlohmann::json& runtime_params) const override;

 private:
  std::string type_;
  OperatorDescriptor descriptor_;
  mutable std::atomic<bool> warned_{false};
};

OperatorDescriptor MakeStubDescriptor(const std::string& type, const std::string& category,
                                      const std::vector<ParamDesc>& iconic_in = {},
                                      const std::vector<ParamDesc>& iconic_out = {});

}  // namespace simple_pipe
