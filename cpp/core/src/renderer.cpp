#include "fusionx/renderer.h"

#include <sstream>

namespace fusionx {

void Renderer::RenderFrame(const ECSWorld& world, int frame_index) const {
  std::ostringstream oss;
  oss << "frame=" << frame_index << " path="
      << (path_ == RenderPath::HighFidelity ? "high-fidelity" : "lightweight")
      << " raytracing=" << (ray_tracing_enabled_ ? "on" : "off")
      << " drawables=" << world.Entities().size();
  Log("Renderer", oss.str());
}

}  // namespace fusionx
