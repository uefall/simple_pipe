#include <gtest/gtest.h>

#include "simple_pipe/data/iconic_object.hpp"
#include "simple_pipe/operators/operator_registry.hpp"

using namespace simple_pipe;

TEST(StubOperatorTest, PresetTypesRegistered) {
  auto& registry = DefaultOperatorRegistry();
  EXPECT_TRUE(registry.Has("grab_image"));
  EXPECT_TRUE(registry.Has("resize"));
  EXPECT_TRUE(registry.Has("collect_result"));
  EXPECT_TRUE(registry.Has("detect_objects"));
  EXPECT_TRUE(registry.Has("evaluate_rules"));
  EXPECT_FALSE(registry.Has("unknown_type"));
}

TEST(StubOperatorTest, StubPassesIconicThrough) {
  auto op = DefaultOperatorRegistry().Create("detect_objects");
  ASSERT_NE(op, nullptr);
  EXPECT_TRUE(op->Descriptor().is_stub);

  OperatorIO in;
  in.iconic_in.push_back(MakeImageIconic(std::make_shared<media::FrameBuffer>()));
  in.ctx.frame_index = 7;

  auto result = op->Execute(in, nlohmann::json::object(), nlohmann::json::object());
  ASSERT_TRUE(result.IsSuccess());
  ASSERT_TRUE(result.value.has_value());
  EXPECT_FALSE(result.value->iconic_out.empty());
  EXPECT_EQ(result.value->ctx.frame_index, 7);
}
