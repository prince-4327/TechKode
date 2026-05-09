#include "fusionx/ecs.h"

#include <algorithm>

namespace fusionx {

EntityId ECSWorld::CreateEntity(const std::string& name) {
  EntityId id = next_id_++;
  names_[id] = Name{name};
  transforms_[id] = Transform{};
  return id;
}

void ECSWorld::DestroyEntity(EntityId id) {
  names_.erase(id);
  transforms_.erase(id);
  rigidbodies_.erase(id);
}

bool ECSWorld::Exists(EntityId id) const {
  return names_.contains(id);
}

void ECSWorld::SetTransform(EntityId id, const Transform& value) {
  if (!Exists(id)) {
    return;
  }
  transforms_[id] = value;
}

std::optional<Transform> ECSWorld::GetTransform(EntityId id) const {
  auto it = transforms_.find(id);
  if (it == transforms_.end()) {
    return std::nullopt;
  }
  return it->second;
}

void ECSWorld::SetRigidbody(EntityId id, const Rigidbody& value) {
  if (!Exists(id)) {
    return;
  }
  rigidbodies_[id] = value;
}

std::optional<Rigidbody> ECSWorld::GetRigidbody(EntityId id) const {
  auto it = rigidbodies_.find(id);
  if (it == rigidbodies_.end()) {
    return std::nullopt;
  }
  return it->second;
}

std::string ECSWorld::GetName(EntityId id) const {
  auto it = names_.find(id);
  if (it == names_.end()) {
    return "Unknown";
  }
  return it->second.value;
}

std::vector<EntityId> ECSWorld::Entities() const {
  std::vector<EntityId> ids;
  ids.reserve(names_.size());
  for (const auto& [id, _] : names_) {
    ids.push_back(id);
  }
  std::sort(ids.begin(), ids.end());
  return ids;
}

void ECSWorld::ForEachDynamicBody(
    const std::function<void(EntityId, Transform&, Rigidbody&)>& fn) {
  for (auto& [id, body] : rigidbodies_) {
    if (!body.dynamic) {
      continue;
    }
    auto tr_it = transforms_.find(id);
    if (tr_it == transforms_.end()) {
      continue;
    }
    fn(id, tr_it->second, body);
  }
}

}  // namespace fusionx
