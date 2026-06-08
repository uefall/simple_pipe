#pragma once

#include <memory>

#include "simple_pipe/media/frame_buffer.hpp"

namespace simple_pipe {

enum class IconicKind { kImage, kRegion, kXld };

struct IconicObject {
  IconicKind kind = IconicKind::kImage;
  std::shared_ptr<media::FrameBuffer> buffer;
};

IconicObject MakeImageIconic(std::shared_ptr<media::FrameBuffer> buffer);

}  // namespace simple_pipe
