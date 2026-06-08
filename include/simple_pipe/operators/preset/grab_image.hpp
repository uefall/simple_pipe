#pragma once

#include "simple_pipe/operators/i_operator.hpp"

namespace simple_pipe {

class GrabImageOperator : public IOperator {
 public:
  OperatorDescriptor Descriptor() const override;
  Result<OperatorIO> Execute(const OperatorIO& in, const nlohmann::json& build_params,
                             const nlohmann::json& runtime_params) const override;
};

}  // namespace simple_pipe
