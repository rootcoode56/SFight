cmake_minimum_required(VERSION 3.16)
project(ShadowFight LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML (version 3.0+)
find_package(SFML COMPONENTS Graphics Window Audio REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Entity.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Boss.cpp
    src/GameState.cpp
)

# Headers
set(HEADERS
    include/Game.h
    include/Entity.h
    include/Player.h
    include/Enemy.h
    include/Boss.h
    include/GameState.h
    include/Constants.h
)

# Executable
add_executable(ShadowFight ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(ShadowFight PRIVATE include)

# Link SFML
target_link_libraries(ShadowFight SFML::Graphics SFML::Window SFML::Audio)

# Copy DLLs on Windows
if(WIN32)
    add_custom_command(TARGET ShadowFight POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SFML::Graphics>
            $<TARGET_FILE:SFML::Window>
            $<TARGET_FILE:SFML::Audio>
            $<TARGET_FILE_DIR:ShadowFight>)
endif()
