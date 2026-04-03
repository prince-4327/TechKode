#include "engine.hpp"

#include <sstream>

namespace techkode {

Engine::Engine(EngineConfig config) : config_(std::move(config)) {}

void Engine::register_feature(const std::string& feature_name) {
    features_.push_back(feature_name);
}

std::string Engine::boot_message() const {
    std::ostringstream out;
    out << "Booting " << config_.app_name
        << " at " << config_.target_fps << " FPS with "
        << features_.size() << " feature(s).";
    return out.str();
}

const std::vector<std::string>& Engine::features() const {
    return features_;
}

} // namespace techkode
