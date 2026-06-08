#pragma once

#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <optional>

#include "simple_pipe/data/operator_io.hpp"
#include "simple_pipe/enums.hpp"

namespace simple_pipe {

class MessageQueue {
 public:
  void SetCapacity(int max_size, DropPolicy policy = DropPolicy::kDropNewest);
  void Push(OperatorIO io);
  std::optional<OperatorIO> Pop(std::chrono::milliseconds timeout = std::chrono::milliseconds(100));
  void Close();
  bool IsClosed() const;

 private:
  mutable std::mutex mutex_;
  std::condition_variable cv_;
  std::deque<OperatorIO> queue_;
  int max_size_ = 8;
  DropPolicy policy_ = DropPolicy::kDropNewest;
  bool closed_ = false;
};

}  // namespace simple_pipe
