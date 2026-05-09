#include "fusionx/scripting.h"

#include <stdexcept>

namespace fusionx {

void EventGraph::AddNode(const EventNode& node) {
  nodes_.push_back(node);
}

std::vector<EventNode> EventGraph::Nodes(EventType type) const {
  std::vector<EventNode> selected;
  selected.reserve(nodes_.size());
  for (const auto& node : nodes_) {
    if (node.type == type) {
      selected.push_back(node);
    }
  }
  return selected;
}

void ScriptRuntime::RegisterFunction(const std::string& name, NativeFn fn) {
  functions_[name] = std::move(fn);
}

bool ScriptRuntime::HasFunction(const std::string& name) const {
  return functions_.contains(name);
}

void ScriptRuntime::Call(const std::string& name, double dt) const {
  auto it = functions_.find(name);
  if (it == functions_.end()) {
    throw std::runtime_error("script function not found: " + name);
  }
  it->second(dt);
}

}  // namespace fusionx
