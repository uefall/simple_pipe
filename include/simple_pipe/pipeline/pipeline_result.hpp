#pragma once

#include <cstdint>
#include <functional>

#include <nlohmann/json.hpp>

#include "simple_pipe/data/control_tuple.hpp"
#include "simple_pipe/data/iconic_object.hpp"

namespace simple_pipe {

struct PipelineResult {
  int64_t frame_index = 0;
  std::vector<IconicObject> iconic;
  ControlTuple control;
  nlohmann::json diagnostics = nlohmann::json::object();
};

using ResultHandler = std::function<void(PipelineResult)>;

}  // namespace simple_pipe
