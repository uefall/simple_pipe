#pragma once

#include "simple_pipe/operators/i_operator.hpp"
#include "simple_pipe/pipeline/pipeline_result.hpp"

namespace simple_pipe {

class CollectResultOperator : public IOperator {
 public:
  OperatorDescriptor Descriptor() const override;
  Result<OperatorIO> Execute(const OperatorIO& in, const nlohmann::json& build_params,
                             const nlohmann::json& runtime_params) const override;

  static PipelineResult ToPipelineResult(const OperatorIO& io);
};

}  // namespace simple_pipe
