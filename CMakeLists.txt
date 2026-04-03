cmake_minimum_required(VERSION 3.16)
project(TechKodeEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(techkode_engine
    engine/core/src/engine.cpp
)

target_include_directories(techkode_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/core/include
)

add_executable(techkode_sample
    samples/cpp/main.cpp
)

target_link_libraries(techkode_sample PRIVATE techkode_engine)
