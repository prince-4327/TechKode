#pragma once

#include "fusionx/common.h"

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace fusionx {

enum class EventType {
  OnStart,
  OnUpdate,
  OnTimer,
  OnCollision
};

struct EventNode {
  EventType type{EventType::OnUpdate};
  std::string condition;
  std::string action;
};

class EventGraph {
 public:
  void AddNode(const EventNode& node);
  std::vector<EventNode> Nodes(EventType type) const;

 private:
  std::vector<EventNode> nodes_;
};

class ScriptRuntime {
 public:
  using NativeFn = std::function<void(double)>;

  void RegisterFunction(const std::string& name, NativeFn fn);
  bool HasFunction(const std::string& name) const;
  void Call(const std::string& name, double dt) const;

 private:
  std::unordered_map<std::string, NativeFn> functions_;
};

}  // namespace fusionx
