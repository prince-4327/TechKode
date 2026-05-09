#include "fusionx/scene.h"

#include <algorithm>

namespace fusionx {

EntityId Scene::CreateNode(ECSWorld& world, const std::string& name, EntityId parent) {
  EntityId id = world.CreateEntity(name);
  parent_of_[id] = parent;
  children_of_[id] = {};
  if (parent != 0) {
    children_of_[parent].push_back(id);
  }
  return id;
}

void Scene::SetParent(EntityId child, EntityId parent) {
  EntityId old_parent = GetParent(child);
  if (old_parent != 0) {
    auto& siblings = children_of_[old_parent];
    siblings.erase(std::remove(siblings.begin(), siblings.end(), child), siblings.end());
  }
  parent_of_[child] = parent;
  if (parent != 0) {
    children_of_[parent].push_back(child);
  }
}

std::vector<EntityId> Scene::GetChildren(EntityId parent) const {
  auto it = children_of_.find(parent);
  if (it == children_of_.end()) {
    return {};
  }
  return it->second;
}

EntityId Scene::GetParent(EntityId child) const {
  auto it = parent_of_.find(child);
  if (it == parent_of_.end()) {
    return 0;
  }
  return it->second;
}

}  // namespace fusionx
