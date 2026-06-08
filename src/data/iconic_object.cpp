#include "simple_pipe/data/iconic_object.hpp"

namespace simple_pipe {

IconicObject MakeImageIconic(std::shared_ptr<media::FrameBuffer> buffer) {
  IconicObject obj;
  obj.kind = IconicKind::kImage;
  obj.buffer = std::move(buffer);
  return obj;
}

}  // namespace simple_pipe
