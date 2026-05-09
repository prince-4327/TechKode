#pragma once

#include "fusionx/common.h"
#include "fusionx/ecs.h"

namespace fusionx {

enum class RenderPath {
  Lightweight,
  HighFidelity
};

class Renderer {
 public:
  void SetPath(RenderPath path) { path_ = path; }
  RenderPath Path() const { return path_; }

  void SetRayTracingEnabled(bool enabled) { ray_tracing_enabled_ = enabled; }
  bool RayTracingEnabled() const { return ray_tracing_enabled_; }

  void RenderFrame(const ECSWorld& world, int frame_index) const;

 private:
  RenderPath path_{RenderPath::Lightweight};
  bool ray_tracing_enabled_{false};
};

}  // namespace fusionx
