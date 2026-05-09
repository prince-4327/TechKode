#include "fusionx/physics.h"

namespace fusionx {

void PhysicsSystem::Step(ECSWorld& world, float dt) const {
  world.ForEachDynamicBody([this, dt](EntityId, Transform& transform, Rigidbody& body) {
    body.vy += gravity_ * dt;
    transform.x += body.vx * dt;
    transform.y += body.vy * dt;
    transform.z += body.vz * dt;

    if (transform.y < 0.0F) {
      transform.y = 0.0F;
      body.vy *= -0.25F;
      if (body.vy > -0.1F && body.vy < 0.1F) {
        body.vy = 0.0F;
      }
    }
  });
}

}  // namespace fusionx
