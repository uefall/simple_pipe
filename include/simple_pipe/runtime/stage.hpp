#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "simple_pipe/operators/i_operator.hpp"
#include "simple_pipe/pipeline/pipeline_result.hpp"
#include "simple_pipe/runtime/message_queue.hpp"

namespace simple_pipe {

class Stage {
 public:
  Stage(std::string id, std::string type, std::shared_ptr<IOperator> op, nlohmann::json build_params);

  const std::string& id() const { return id_; }
  const std::string& type() const { return type_; }

  void SetUpstreamIds(std::vector<std::string> ids);
  void AddInputQueue(std::shared_ptr<MessageQueue> queue);
  void AddOutputQueue(std::shared_ptr<MessageQueue> queue);
  void SetRuntimeParams(const nlohmann::json& runtime_params);
  void SetResultHandler(ResultHandler handler);
  void SetQueueCapacity(int capacity, DropPolicy policy);

  void Start();
  void Stop();
  void Inject(OperatorIO io);

 private:
  void RunLoop();
  std::optional<OperatorIO> CollectFanIn(OperatorIO incoming);
  void Dispatch(const OperatorIO& io);

  std::string id_;
  std::string type_;
  std::shared_ptr<IOperator> op_;
  nlohmann::json build_params_;
  nlohmann::json runtime_params_;

  std::vector<std::string> upstream_ids_;
  std::vector<std::shared_ptr<MessageQueue>> in_queues_;
  std::vector<std::shared_ptr<MessageQueue>> out_queues_;

  std::mutex fanin_mutex_;
  std::unordered_map<int64_t, std::unordered_map<std::string, OperatorIO>> fanin_pending_;

  ResultHandler result_handler_;
  std::atomic<bool> running_{false};
  std::thread thread_;
};

}  // namespace simple_pipe
