#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "simple_pipe/operators/i_operator.hpp"

namespace simple_pipe {

using OperatorFactory = std::function<std::shared_ptr<IOperator>()>;

class OperatorRegistry {
 public:
  void Register(const std::string& type, OperatorFactory factory);
  std::shared_ptr<IOperator> Create(const std::string& type) const;
  bool Has(const std::string& type) const;

 private:
  std::unordered_map<std::string, OperatorFactory> factories_;
};

OperatorRegistry& DefaultOperatorRegistry();

#define REGISTER_OPERATOR(registry, type_name, class_name) \
  (registry).Register((type_name), []() { return std::make_shared<class_name>(); })

void RegisterPresetOperators(OperatorRegistry& registry);

}  // namespace simple_pipe
