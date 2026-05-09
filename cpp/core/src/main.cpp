#include "engine.h"

#include <iomanip>
#include <sstream>

int main() {
  using namespace fusionx;

  Engine engine;

  auto player = engine.ActiveScene().CreateNode(engine.World(), "Player");
  engine.World().SetTransform(player, Transform{0.0F, 5.0F, 0.0F});
  engine.World().SetRigidbody(player, Rigidbody{2.0F, 0.0F, 0.0F, 1.0F, true});

  engine.Assets().Register(AssetRecord{"mesh_player", AssetType::Mesh, "assets/player.glb", false});
  engine.Events().AddNode(EventNode{EventType::OnStart, "true", "Initialize gameplay systems"});
  engine.Events().AddNode(EventNode{EventType::OnUpdate, "every_frame", "Run movement and abilities"});

  engine.Scripts().RegisterFunction("tick_player", [&engine, player](double) {
    auto transform = engine.World().GetTransform(player);
    if (!transform.has_value()) {
      return;
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "player_pos=(" << transform->x << "," << transform->y << "," << transform->z
        << ")";
    Log("Gameplay", oss.str());
  });

  engine.RegisterUpdateSystem([player](Engine& e, double dt) {
    if (e.Scripts().HasFunction("tick_player")) {
      e.Scripts().Call("tick_player", dt);
    }

    auto rigidbody = e.World().GetRigidbody(player);
    if (!rigidbody.has_value()) {
      return;
    }

    Rigidbody updated = rigidbody.value();
    updated.vx += static_cast<float>(0.05 * dt);
    e.World().SetRigidbody(player, updated);
  });

  engine.Run(5, 0.016);
  return 0;
}
