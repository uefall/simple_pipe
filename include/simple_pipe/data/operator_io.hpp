#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "simple_pipe/data/control_tuple.hpp"
#include "simple_pipe/data/iconic_object.hpp"

namespace simple_pipe {

struct ExecutionContext {
  int64_t frame_index = 0;
  int channel_index = 0;
  bool eos = false;
  std::optional<std::string> upstream_id;
};

struct OperatorIO {
  std::vector<IconicObject> iconic_in;
  std::vector<IconicObject> iconic_out;
  ControlTuple ctrl_in;
  ControlTuple ctrl_out;
  ExecutionContext ctx;
  nlohmann::json tags = nlohmann::json::object();

  OperatorIO ShallowCopy() const;
};

OperatorIO MergeFanIn(const std::vector<OperatorIO>& parts, const std::vector<std::string>& upstream_ids);

}  // namespace simple_pipe
