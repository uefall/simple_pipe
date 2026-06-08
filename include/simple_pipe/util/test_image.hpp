#pragma once

#include <cstdint>
#include <memory>

#include "simple_pipe/data/iconic_object.hpp"

namespace simple_pipe {

IconicObject MakeTestImage(int width, int height, int64_t fill_value = 128);

}  // namespace simple_pipe
