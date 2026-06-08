#pragma once

#include <nlohmann/json.hpp>

#include "simple_pipe/data/operator_io.hpp"
#include "simple_pipe/operators/operator_descriptor.hpp"
#include "simple_pipe/result.hpp"

namespace simple_pipe {

class IOperator {
 public:
  virtual ~IOperator() = default;
  virtual OperatorDescriptor Descriptor() const = 0;
  virtual Result<OperatorIO> Execute(const OperatorIO& in, const nlohmann::json& build_params,
                                     const nlohmann::json& runtime_params) const = 0;
};

}  // namespace simple_pipe
