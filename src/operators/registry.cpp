#include "simple_pipe/operators/operator_registry.hpp"

#include "simple_pipe/operators/preset/collect_result.hpp"
#include "simple_pipe/operators/preset/grab_image.hpp"
#include "simple_pipe/operators/preset/resize.hpp"
#include "simple_pipe/operators/stub_operator.hpp"

namespace simple_pipe {

void OperatorRegistry::Register(const std::string& type, OperatorFactory factory) {
  factories_[type] = std::move(factory);
}

std::shared_ptr<IOperator> OperatorRegistry::Create(const std::string& type) const {
  auto it = factories_.find(type);
  if (it == factories_.end()) {
    return nullptr;
  }
  return it->second();
}

bool OperatorRegistry::Has(const std::string& type) const { return factories_.count(type) > 0; }

OperatorRegistry& DefaultOperatorRegistry() {
  static OperatorRegistry registry;
  static bool initialized = false;
  if (!initialized) {
    RegisterPresetOperators(registry);
    initialized = true;
  }
  return registry;
}

void RegisterPresetOperators(OperatorRegistry& registry) {
  REGISTER_OPERATOR(registry, "grab_image", GrabImageOperator);
  REGISTER_OPERATOR(registry, "resize", ResizeOperator);
  REGISTER_OPERATOR(registry, "collect_result", CollectResultOperator);

  auto reg_stub = [&](const std::string& type, const std::string& category) {
    registry.Register(type, [type, category]() {
      return std::make_shared<StubOperator>(type, MakeStubDescriptor(type, category));
    });
  };

  reg_stub("read_image", "Acquisition");
  reg_stub("rgb_to_gray", "Filter");
  reg_stub("gauss_filter", "Filter");
  reg_stub("threshold", "Segmentation");
  reg_stub("connection", "Segmentation");
  reg_stub("select_shape", "Segmentation");
  reg_stub("detect_objects", "Matching");
  reg_stub("find_shape_model", "Matching");
  reg_stub("measure_pairs", "Matching");
  reg_stub("merge_channels", "Fusion");
  reg_stub("track_objects", "Tracking");
  reg_stub("evaluate_rules", "Decision");
}

}  // namespace simple_pipe
