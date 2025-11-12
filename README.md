# Shadow Fight - 2D Fighting Game

A stylish 2D shadow fighting game built with C++ and SFML, inspired by Shadow Fight. Battle through waves of enemies and defeat the final boss in this challenging combat experience.

## Features

- **Silhouette-Style Graphics**: Black shadow fighters with glowing outlines on a dark, atmospheric background
- **Three Difficulty Levels**: Easy, Medium, and Hard with scaled enemy stats
- **Advanced Combat System**:
  - **Attack**: Deal damage to enemies (SPACE)
  - **Block**: Reduce incoming damage by 70% (S)
  - **Dodge**: Become invulnerable and dash quickly (SHIFT)
  - **Jump**: Navigate the battlefield (W)
- **Wave-Based Gameplay**: Fight through 3 waves of enemies before facing the boss
- **Boss Battle**: Final challenging boss that enrages at low health
- **Health System**: Visual health bars for player with real-time updates
- **Score System**: Earn points for defeating enemies and the boss
- **Respawn Functionality**: Restart after defeat to try again

## Controls

| Key | Action |
|-----|--------|
| A/D | Move Left/Right |
| W | Jump |
| SPACE | Attack |
| S | Block |
| SHIFT | Dodge |
| R | Restart (after Game Over/Victory) |
| ESC | Return to Menu |
| 1/2/3 | Select Difficulty (Menu) |
| ENTER | Start Game (Menu) |

## Requirements

- **C++ Compiler**: Supporting C++17 or later (MSVC, GCC, or Clang)
- **CMake**: Version 3.16 or higher
- **SFML**: Version 2.5 or higher (System, Window, Graphics, Audio modules)

## Building on Windows

### Option 1: Using vcpkg (Recommended)

1. Install vcpkg:
```powershell
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
```

2. Install SFML:
```powershell
.\vcpkg install sfml:x64-windows
```

3. Build the project:
```powershell
cd F:\SFight
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

### Option 2: Manual SFML Installation

1. Download SFML 2.5+ from https://www.sfml-dev.org/download.php
2. Extract to a location (e.g., `C:\SFML`)
3. Set environment variable:
```powershell
$env:SFML_DIR="C:\SFML\lib\cmake\SFML"
```
4. Build:
```powershell
cd F:\SFight
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Option 3: Using Visual Studio

1. Open Visual Studio 2019/2022
2. Select "Open a local folder" and choose `F:\SFight`
3. CMake will configure automatically
4. Build → Build All

## Running the Game

After building:

```powershell
cd F:\SFight\build\Release  # or Debug
.\ShadowFight.exe
```

## Gameplay Tips

1. **Master Dodging**: The dodge makes you invulnerable - use it to avoid enemy attacks
2. **Block Strategically**: Blocking reduces damage but you can't move
3. **Combo Attacks**: Attack rapidly when enemies are vulnerable
4. **Boss Strategy**: The boss becomes more aggressive when low on health - stay defensive
5. **Difficulty Scaling**: 
   - Easy: 70% enemy stats
   - Medium: 100% enemy stats
   - Hard: 150% enemy stats

## Game States

- **Menu**: Select difficulty and start game
- **Playing**: Fight waves of enemies
- **Game Over**: Player defeated - press R to restart
- **Victory**: Boss defeated - press R to play again

## Project Structure

```
SFight/
├── include/          # Header files
│   ├── Constants.h   # Game constants and enums
│   ├── Entity.h      # Base entity class
│   ├── Player.h      # Player character
│   ├── Enemy.h       # Enemy AI
│   ├── Boss.h        # Boss character
│   ├── GameState.h   # State management
│   └── Game.h        # Main game loop
├── src/             # Implementation files
│   ├── main.cpp
│   ├── Entity.cpp
│   ├── Player.cpp
│   ├── Enemy.cpp
│   ├── Boss.cpp
│   ├── GameState.cpp
│   └── Game.cpp
├── CMakeLists.txt   # Build configuration
└── README.md        # This file
```

## Customization

You can modify game parameters in `include/Constants.h`:

- Player health, speed, attack damage
- Enemy stats and AI behavior
- Boss stats and enrage threshold
- Wave configuration
- Visual colors and effects

## Troubleshooting

**Font Not Loading**: The game uses `C:/Windows/Fonts/arial.ttf`. If you see a warning, make sure this file exists or update the path in `GameState.cpp`.

**SFML Not Found**: Ensure SFML is properly installed and CMake can find it via `SFML_DIR` environment variable.

**DLLs Missing**: On Windows, SFML DLLs should be copied automatically. If not, manually copy them from SFML's bin folder to your executable directory.

## License

This is a demonstration project. Feel free to use and modify as needed.

## Credits

Built with:
- **SFML** (Simple and Fast Multimedia Library)
- **C++17** Standard Library

Inspired by Shadow Fight series.
