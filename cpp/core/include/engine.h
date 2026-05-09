#pragma once

#include "fusionx/assets.h"
#include "fusionx/common.h"
#include "fusionx/ecs.h"
#include "fusionx/physics.h"
#include "fusionx/renderer.h"
#include "fusionx/scene.h"
#include "fusionx/scripting.h"

#include <functional>
#include <string>
#include <vector>

namespace fusionx {

class Engine {
 public:
  using UpdateSystem = std::function<void(Engine&, double)>;

  Engine();

  ECSWorld& World() { return world_; }
  Scene& ActiveScene() { return scene_; }
  Renderer& Render() { return renderer_; }
  PhysicsSystem& Physics() { return physics_; }
  AssetRegistry& Assets() { return assets_; }
  ScriptRuntime& Scripts() { return scripts_; }
  EventGraph& Events() { return events_; }

  void RegisterUpdateSystem(UpdateSystem system);
  void Run(int frames, double dt);

 private:
  void RunEventGraph(double dt);

  ECSWorld world_;
  Scene scene_{"MainScene"};
  Renderer renderer_;
  PhysicsSystem physics_;
  AssetRegistry assets_;
  ScriptRuntime scripts_;
  EventGraph events_;
  std::vector<UpdateSystem> update_systems_;
};

}  // namespace fusionx
