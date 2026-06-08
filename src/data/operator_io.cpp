#include "simple_pipe/data/operator_io.hpp"

namespace simple_pipe {

OperatorIO OperatorIO::ShallowCopy() const {
  OperatorIO copy = *this;
  return copy;
}

OperatorIO MergeFanIn(const std::vector<OperatorIO>& parts, const std::vector<std::string>& upstream_ids) {
  OperatorIO merged;
  if (parts.empty()) {
    return merged;
  }

  merged.ctx = parts.front().ctx;
  merged.ctx.upstream_id.reset();

  for (const auto& part : parts) {
    merged.iconic_in.insert(merged.iconic_in.end(), part.iconic_in.begin(), part.iconic_in.end());
    merged.iconic_out.insert(merged.iconic_out.end(), part.iconic_out.begin(), part.iconic_out.end());
    merged.ctrl_in.insert(merged.ctrl_in.end(), part.ctrl_in.begin(), part.ctrl_in.end());
    merged.ctrl_out.insert(merged.ctrl_out.end(), part.ctrl_out.begin(), part.ctrl_out.end());
  }

  for (size_t i = 0; i < parts.size() && i < upstream_ids.size(); ++i) {
    merged.tags[upstream_ids[i]] = {{"frame_index", parts[i].ctx.frame_index}};
  }
  return merged;
}

}  // namespace simple_pipe
