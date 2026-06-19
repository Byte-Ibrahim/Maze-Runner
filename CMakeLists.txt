cmake_minimum_required(VERSION 3.15)
project(SFMLGame VERSION 1.0.0 LANGUAGES CXX)

# Using C++20 or C++23 pairs perfectly with GCC 16
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CMake will automatically find it in your system paths
find_package(SFML 3 COMPONENTS Graphics Window System Audio Network REQUIRED)

add_executable(SFMLGame Group.cpp)
target_link_libraries(SFMLGame PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio SFML::Network)