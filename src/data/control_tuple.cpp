#include "simple_pipe/data/control_tuple.hpp"

namespace simple_pipe {

nlohmann::json ControlTupleToJson(const ControlTuple& tuple) {
  nlohmann::json arr = nlohmann::json::array();
  for (const auto& value : tuple) {
    std::visit(
        [&](auto&& arg) {
          using T = std::decay_t<decltype(arg)>;
          if constexpr (std::is_same_v<T, std::monostate>) {
            arr.push_back(nullptr);
          } else {
            arr.push_back(arg);
          }
        },
        value);
  }
  return arr;
}

}  // namespace simple_pipe
