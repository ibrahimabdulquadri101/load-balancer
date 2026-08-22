cmake_minimum_required(VERSION 3.16)
project(simple_load_balancer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for editor tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_executable(simple_load_balancer
    src/main.cpp
    src/Proxy.cpp
    src/ServerPool.cpp
    src/HealthChecker.cpp
    src/Balancer.cpp
    src/CLI.cpp
)

target_include_directories(simple_load_balancer PRIVATE include)
target_link_libraries(simple_load_balancer PRIVATE Threads::Threads)
