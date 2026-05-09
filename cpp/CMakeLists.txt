cmake_minimum_required(VERSION 3.16)
project(FusionXEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fusionx_engine
  core/src/main.cpp
  core/src/engine.cpp
  core/src/assets.cpp
  core/src/ecs.cpp
  core/src/physics.cpp
  core/src/renderer.cpp
  core/src/scene.cpp
  core/src/scripting.cpp
)

target_include_directories(fusionx_engine PRIVATE core/include)
