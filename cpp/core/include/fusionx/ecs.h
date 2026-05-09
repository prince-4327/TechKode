#pragma once

#include "fusionx/common.h"

#include <functional>
#include <optional>
#include <unordered_map>
#include <vector>

namespace fusionx {

struct Transform {
  float x{0.0F};
  float y{0.0F};
  float z{0.0F};
};

struct Rigidbody {
  float vx{0.0F};
  float vy{0.0F};
  float vz{0.0F};
  float mass{1.0F};
  bool dynamic{true};
};

struct Name {
  std::string value;
};

class ECSWorld {
 public:
  EntityId CreateEntity(const std::string& name = "Entity");
  void DestroyEntity(EntityId id);
  bool Exists(EntityId id) const;

  void SetTransform(EntityId id, const Transform& value);
  std::optional<Transform> GetTransform(EntityId id) const;

  void SetRigidbody(EntityId id, const Rigidbody& value);
  std::optional<Rigidbody> GetRigidbody(EntityId id) const;

  std::string GetName(EntityId id) const;
  std::vector<EntityId> Entities() const;

  void ForEachDynamicBody(const std::function<void(EntityId, Transform&, Rigidbody&)>& fn);

 private:
  EntityId next_id_{1};
  std::unordered_map<EntityId, Name> names_;
  std::unordered_map<EntityId, Transform> transforms_;
  std::unordered_map<EntityId, Rigidbody> rigidbodies_;
};

}  // namespace fusionx
