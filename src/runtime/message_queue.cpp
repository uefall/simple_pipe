#include "simple_pipe/runtime/message_queue.hpp"

#include <algorithm>

namespace simple_pipe {

void MessageQueue::SetCapacity(int max_size, DropPolicy policy) {
  std::lock_guard<std::mutex> lock(mutex_);
  max_size_ = std::max(1, max_size);
  policy_ = policy;
}

void MessageQueue::Push(OperatorIO io) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (closed_) {
    return;
  }
  if (static_cast<int>(queue_.size()) >= max_size_) {
    if (policy_ == DropPolicy::kDropNewest) {
      return;
    }
    if (!queue_.empty()) {
      queue_.pop_front();
    }
  }
  queue_.push_back(std::move(io));
  cv_.notify_one();
}

std::optional<OperatorIO> MessageQueue::Pop(std::chrono::milliseconds timeout) {
  std::unique_lock<std::mutex> lock(mutex_);
  if (!cv_.wait_for(lock, timeout, [this] { return !queue_.empty() || closed_; })) {
    return std::nullopt;
  }
  if (queue_.empty()) {
    return std::nullopt;
  }
  OperatorIO io = std::move(queue_.front());
  queue_.pop_front();
  return io;
}

void MessageQueue::Close() {
  {
    std::lock_guard<std::mutex> lock(mutex_);
    closed_ = true;
  }
  cv_.notify_all();
}

bool MessageQueue::IsClosed() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return closed_;
}

}  // namespace simple_pipe
