#pragma once

#include <string>
#include <vector>

namespace simple_pipe {

enum class ParamKind { kImage, kRegion, kXld, kInt, kDouble, kString, kBool };

struct ParamDesc {
  std::string name;
  ParamKind kind = ParamKind::kImage;
};

struct OperatorDescriptor {
  std::string name;
  std::string category;
  std::vector<ParamDesc> iconic_in;
  std::vector<ParamDesc> iconic_out;
  std::vector<ParamDesc> ctrl_in;
  std::vector<ParamDesc> ctrl_out;
  bool is_stub = false;
};

}  // namespace simple_pipe
