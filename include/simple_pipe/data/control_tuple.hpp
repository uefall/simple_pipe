#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

#include <nlohmann/json.hpp>

namespace simple_pipe {

using ControlValue = std::variant<std::monostate, int64_t, double, std::string, bool>;

struct ControlTuple : std::vector<ControlValue> {};

nlohmann::json ControlTupleToJson(const ControlTuple& tuple);

}  // namespace simple_pipe
