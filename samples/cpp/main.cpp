#include "engine.hpp"

#include <iostream>

int main() {
    techkode::Engine engine({"TechKodePrototype", 120});
    engine.register_feature("renderer");
    engine.register_feature("ecs");
    engine.register_feature("asset_pipeline");

    std::cout << engine.boot_message() << '\n';
    return 0;
}
