cmake_minimum_required(VERSION 3.16)
project(ShadowFight LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download and build SFML 3 automatically (requires Git and internet on first configure)
include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)      # static link: no DLLs to copy
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)       # game doesn't use audio
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SFML)

add_executable(ShadowFight
    src/main.cpp
    src/Game.cpp
    src/Entity.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Boss.cpp
    src/GameState.cpp
)

target_include_directories(ShadowFight PRIVATE include)
target_link_libraries(ShadowFight PRIVATE SFML::Graphics)