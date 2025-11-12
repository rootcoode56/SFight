# Shadow Fight - Project Overview

## 🎮 Game Summary

**Shadow Fight** is a complete 2D fighting game built entirely in C++ using the SFML library. The game features shadow-style silhouette graphics, wave-based combat, three difficulty levels, and a challenging boss battle.

## ✨ Key Features Implemented

### 1. **Combat System**
- **Attack System**: Space bar for melee attacks with range and damage calculations
- **Defensive Mechanics**: 
  - Block (S key) - Reduces damage by 70%
  - Dodge (Shift key) - Complete invulnerability with quick dash
- **Collision Detection**: Accurate hit detection for all combat interactions
- **Combat States**: Idle, Moving, Attacking, Blocking, Dodging, Hurt, Dead

### 2. **Enemy AI**
- **Smart Pathfinding**: Enemies move toward player intelligently
- **Attack Patterns**: Timing-based attack cooldowns
- **Difficulty Scaling**: Stats scale with selected difficulty
- **Boss AI**: Enhanced behavior with enrage mechanic at 30% health

### 3. **Visual Design**
- **Shadow Aesthetic**: Black silhouettes with colored outlines
- **Dark Background**: Atmospheric black/gray environment
- **Visual Feedback**: 
  - Pulsing animations during attacks
  - Transparency during dodge
  - Color changes when damaged
  - Boss glow effect when enraged

### 4. **Game Progression**
- **Wave System**: 3 waves of enemies (3 enemies per wave)
- **Boss Battle**: Final challenging opponent after clearing waves
- **Score System**: Points for defeating enemies (100) and boss (1000)
- **Difficulty Levels**:
  - Easy: 70% enemy stats
  - Medium: 100% enemy stats (default)
  - Hard: 150% enemy stats

### 5. **User Interface**
- **Main Menu**: Difficulty selection with visual indicators
- **HUD Display**:
  - Player health bar with percentage
  - Current score
  - Wave counter
  - Difficulty indicator
- **Game Over Screen**: Score display with restart option
- **Victory Screen**: Celebration message with final score

### 6. **Game States**
- **Menu**: Initial difficulty selection
- **Playing**: Active gameplay
- **Game Over**: Player defeat with respawn option
- **Victory**: Boss defeated with replay option

### 7. **Controls**
- **Movement**: A/D for left/right, W for jump
- **Combat**: Space for attack, S for block, Shift for dodge
- **System**: R for restart, ESC for menu

## 🏗️ Architecture

### Class Structure

```
Entity (Abstract Base)
├── Player
│   ├── Input handling
│   ├── Combat mechanics
│   └── Special abilities (dodge, block)
├── Enemy
│   ├── Basic AI
│   └── Difficulty scaling
└── Boss
    ├── Enhanced AI
    └── Enrage mechanic

GameState
├── Menu rendering
├── HUD rendering
├── Game over/victory screens
└── Difficulty management

Game (Main Loop)
├── Event processing
├── Update logic
├── Render pipeline
├── Combat handling
└── Wave management
```

### Design Patterns Used

1. **Entity Component Pattern**: Base Entity class with specialized children
2. **State Machine**: Game states and entity states
3. **Singleton-like Game Manager**: Central Game class coordinating all systems
4. **Smart Pointers**: Unique pointers for memory safety

## 📁 File Organization

```
SFight/
├── include/              # Header files (.h)
│   ├── Constants.h       # Game configuration
│   ├── Entity.h          # Base entity
│   ├── Player.h          # Player character
│   ├── Enemy.h           # Enemy character
│   ├── Boss.h            # Boss character
│   ├── GameState.h       # State management
│   └── Game.h            # Main game loop
│
├── src/                  # Implementation files (.cpp)
│   ├── main.cpp          # Entry point
│   ├── Entity.cpp        # Base entity implementation
│   ├── Player.cpp        # Player logic
│   ├── Enemy.cpp         # Enemy AI
│   ├── Boss.cpp          # Boss AI
│   ├── GameState.cpp     # State rendering
│   └── Game.cpp          # Game loop & combat
│
├── CMakeLists.txt        # Build configuration
├── build.ps1             # PowerShell build script
├── quick_build.bat       # Windows batch build script
├── README.md             # User documentation
├── INSTALL.md            # Installation guide
└── .gitignore            # Version control ignore rules
```

## 🎯 Technical Highlights

### Physics
- **Gravity System**: Realistic falling with 980 units/s²
- **Ground Collision**: Accurate landing detection
- **Smooth Movement**: Delta-time based updates for consistent framerate

### Animation
- **State-based Animation**: Different visual effects per state
- **Pulsing Effects**: Sine-wave based outline thickness changes
- **Transparency**: Alpha channel manipulation for dodge effect

### Performance
- **60 FPS Cap**: Smooth gameplay experience
- **Delta Time**: Frame-independent movement
- **Efficient Collision**: Bounding box checks only when needed
- **Memory Management**: Smart pointers prevent leaks

## 🔧 Customization Points

All game parameters can be easily modified in `include/Constants.h`:

- **Window Size**: Currently 1280x720
- **Player Stats**: Health, speed, damage, dodge duration
- **Enemy Stats**: Health, speed, damage, attack cooldown
- **Boss Stats**: Enhanced stats with enrage threshold
- **Wave Configuration**: Enemies per wave, total waves
- **Visual Colors**: All entity outlines and UI colors
- **Physics**: Gravity, jump strength, ground level

## 📊 Statistics

- **Total Files**: 20 (8 headers, 7 implementations, 5 project files)
- **Lines of Code**: ~2,000+ lines
- **Classes**: 6 main classes (Entity, Player, Enemy, Boss, GameState, Game)
- **Game States**: 4 (Menu, Playing, Game Over, Victory)
- **Entity States**: 7 (Idle, Moving, Attacking, Blocking, Dodging, Hurt, Dead)

## 🚀 Build Options

### Quick Build
```powershell
.\build.ps1 -Run          # Build and run
.\quick_build.bat         # Simple batch build
```

### Advanced Build
```powershell
.\build.ps1 -Clean        # Clean build
.\build.ps1 -Config Debug # Debug build
```

### Visual Studio
- Open folder in VS 2019/2022
- CMake configures automatically
- Build → Build All

## 🎨 Visual Style

The game uses a minimalist shadow aesthetic:
- **Background**: Very dark gray/black (15, 15, 20)
- **Entities**: Pure black (0, 0, 0) with colored outlines
- **Player**: Blue outline (100, 150, 255)
- **Enemy**: Red outline (255, 50, 50)
- **Boss**: Dark red outline (200, 0, 0), turns orange when enraged
- **UI**: Clean, contrasting colors for readability

## 🎮 Gameplay Balance

### Easy Mode
- Enemy Health: 35 HP
- Enemy Damage: 7 HP
- Boss Health: 140 HP
- Best for beginners

### Medium Mode (Default)
- Enemy Health: 50 HP
- Enemy Damage: 10 HP
- Boss Health: 200 HP
- Balanced experience

### Hard Mode
- Enemy Health: 75 HP
- Enemy Damage: 15 HP
- Boss Health: 300 HP
- Boss attacks 30% faster when enraged
- Challenging for experienced players

## 📝 Future Enhancement Ideas

Potential additions (not implemented):
- Sound effects and background music (SFML Audio ready)
- Multiple attack combos
- Special moves or power-ups
- Additional enemy types
- More boss mechanics
- Particle effects
- Animation sprites instead of rectangles
- Persistent high score system
- Multiple levels/arenas

## 🏆 Achievements in This Project

✅ Complete game loop with all core systems
✅ Responsive combat mechanics
✅ AI with multiple behaviors
✅ Smooth 60 FPS performance
✅ Clean, maintainable code structure
✅ Comprehensive build system
✅ Cross-compilation support (Windows/Linux via SFML)
✅ Memory-safe with smart pointers
✅ Scalable difficulty system
✅ Full UI/UX implementation

## 📖 Learning Outcomes

This project demonstrates:
- **OOP Principles**: Inheritance, polymorphism, encapsulation
- **Game Development**: Game loops, state management, input handling
- **C++ Best Practices**: RAII, smart pointers, const correctness
- **Build Systems**: CMake configuration, multi-platform builds
- **Graphics Programming**: 2D rendering, collision detection
- **AI Implementation**: Pathfinding, behavior trees (simple)

---

**Built with ❤️ using C++17 and SFML 2.5+**
