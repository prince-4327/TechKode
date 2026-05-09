#pragma once

#include "fusionx/ecs.h"

namespace fusionx {

class PhysicsSystem {
 public:
  void SetGravity(float gravity) { gravity_ = gravity; }
  float Gravity() const { return gravity_; }

  void Step(ECSWorld& world, float dt) const;

 private:
  float gravity_{-9.81F};
};

}  // namespace fusionx
