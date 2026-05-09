#pragma once

#include "fusionx/common.h"
#include "fusionx/ecs.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace fusionx {

class Scene {
 public:
  explicit Scene(std::string name = "Untitled") : name_(std::move(name)) {}

  EntityId CreateNode(ECSWorld& world, const std::string& name, EntityId parent = 0);
  void SetParent(EntityId child, EntityId parent);
  std::vector<EntityId> GetChildren(EntityId parent) const;
  EntityId GetParent(EntityId child) const;
  std::string Name() const { return name_; }

 private:
  std::string name_;
  std::unordered_map<EntityId, EntityId> parent_of_;
  std::unordered_map<EntityId, std::vector<EntityId>> children_of_;
};

}  // namespace fusionx
