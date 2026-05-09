#pragma once

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

namespace fusionx {

using EntityId = std::uint64_t;

inline void Log(const std::string& area, const std::string& message) {
  std::cout << "[FusionX][" << area << "] " << message << '\n';
}

class Timer {
 public:
  void Start() { start_ = std::chrono::steady_clock::now(); }
  double ElapsedSeconds() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now - start_).count();
  }

 private:
  std::chrono::steady_clock::time_point start_{std::chrono::steady_clock::now()};
};

}  // namespace fusionx
