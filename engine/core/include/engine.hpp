#pragma once

#include <string>
#include <vector>

namespace techkode {

struct EngineConfig {
    std::string app_name{"TechKodeApp"};
    int target_fps{60};
};

class Engine {
public:
    explicit Engine(EngineConfig config);

    void register_feature(const std::string& feature_name);
    std::string boot_message() const;
    const std::vector<std::string>& features() const;

private:
    EngineConfig config_;
    std::vector<std::string> features_;
};

} // namespace techkode
