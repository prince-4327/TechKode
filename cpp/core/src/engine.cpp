#include "engine.h"

#include <sstream>

namespace fusionx {

Engine::Engine() {
  renderer_.SetPath(RenderPath::HighFidelity);
  renderer_.SetRayTracingEnabled(false);
}

void Engine::RegisterUpdateSystem(UpdateSystem system) {
  update_systems_.push_back(std::move(system));
}

void Engine::RunEventGraph(double dt) {
  static bool start_events_emitted = false;
  if (!start_events_emitted) {
    for (const auto& start : events_.Nodes(EventType::OnStart)) {
      Log("EventGraph", "OnStart: " + start.action);
    }
    start_events_emitted = true;
  }

  for (const auto& update : events_.Nodes(EventType::OnUpdate)) {
    Log("EventGraph", "OnUpdate: " + update.action + " dt=" + std::to_string(dt));
  }
}

void Engine::Run(int frames, double dt) {
  Log("Engine", "FusionX runtime started");

  for (int frame = 0; frame < frames; ++frame) {
    RunEventGraph(dt);

    for (auto& system : update_systems_) {
      system(*this, dt);
    }

    physics_.Step(world_, static_cast<float>(dt));
    renderer_.RenderFrame(world_, frame);

    std::ostringstream oss;
    oss << "frame " << frame << " complete";
    Log("Engine", oss.str());
  }

  Log("Engine", "FusionX runtime shutdown");
}

}  // namespace fusionx
