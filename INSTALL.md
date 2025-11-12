# Shadow Fight - Quick Installation Guide

## Prerequisites

Before building the game, ensure you have:

1. **Windows 10/11** (64-bit)
2. **CMake** (3.16+) - Download from https://cmake.org/download/
3. **Visual Studio 2019/2022** or **MinGW-w64**
4. **SFML 2.5+** - See installation methods below

## Step-by-Step Installation

### Method 1: Using vcpkg (Easiest - Recommended)

**Step 1: Install vcpkg**
```powershell
# Clone vcpkg
cd C:\
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Integrate with system
.\vcpkg integrate install
```

**Step 2: Install SFML**
```powershell
# For 64-bit Windows
.\vcpkg install sfml:x64-windows
```

**Step 3: Build Shadow Fight**
```powershell
cd F:\SFight

# Option A: Using PowerShell script
.\build.ps1 -Run

# Option B: Manual build
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

**Step 4: Run the game**
```powershell
.\build\Release\ShadowFight.exe
```

---

### Method 2: Using Pre-built SFML

**Step 1: Download SFML**
1. Go to https://www.sfml-dev.org/download.php
2. Download SFML 2.6.1 for Visual C++ (or your compiler)
3. Extract to `C:\SFML`

**Step 2: Set environment variable**
```powershell
# Temporarily (current session only)
$env:SFML_DIR="C:\SFML\lib\cmake\SFML"

# Or permanently via System Properties
# System Properties > Advanced > Environment Variables
# Add New System Variable: SFML_DIR = C:\SFML\lib\cmake\SFML
```

**Step 3: Build**
```powershell
cd F:\SFight
.\quick_build.bat
```

---

### Method 3: Using Visual Studio

**Step 1: Install SFML via vcpkg (as in Method 1)**

**Step 2: Open in Visual Studio**
1. Launch Visual Studio 2019/2022
2. Select "Open a local folder"
3. Navigate to `F:\SFight` and select the folder

**Step 3: Configure CMake**
- Visual Studio will detect CMakeLists.txt automatically
- If using vcpkg, VS should find SFML automatically
- Otherwise, configure SFML_DIR in CMake settings

**Step 4: Build**
- Select "Build > Build All" or press `Ctrl+Shift+B`
- The executable will be in `out/build/x64-Release/`

**Step 5: Run**
- Select "Debug > Start Without Debugging" or press `Ctrl+F5`

---

## Verification

After building, your project structure should look like:

```
F:\SFight\
├── build\
│   └── Release\
│       ├── ShadowFight.exe    ← Your game!
│       ├── sfml-system-2.dll
│       ├── sfml-window-2.dll
│       ├── sfml-graphics-2.dll
│       └── sfml-audio-2.dll
```

---

## Troubleshooting

### Issue: "Could not find SFML"

**Solution:**
- Ensure SFML is installed via vcpkg or manually
- Set SFML_DIR environment variable correctly
- For vcpkg, pass toolchain file to CMake:
  ```powershell
  cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
  ```

### Issue: "Missing DLL files"

**Solution:**
- SFML DLLs should copy automatically
- If not, manually copy from:
  - vcpkg: `C:\vcpkg\installed\x64-windows\bin\`
  - Manual: `C:\SFML\bin\`
- Copy `sfml-*.dll` files to your executable directory

### Issue: "Font not loading"

**Solution:**
- The game uses `C:/Windows/Fonts/arial.ttf`
- This should exist on all Windows systems
- If missing, update path in `src/GameState.cpp` line 7

### Issue: CMake version error

**Solution:**
- Update CMake to 3.16 or higher
- Download from https://cmake.org/download/

### Issue: Compiler not found

**Solution:**
- Install Visual Studio 2019/2022 with "Desktop development with C++"
- Or install MinGW-w64 from https://winlibs.com/

---

## Quick Build Commands Reference

```powershell
# Clean build
.\build.ps1 -Clean

# Build and run
.\build.ps1 -Run

# Debug build
.\build.ps1 -Config Debug

# With specific vcpkg toolchain
.\build.ps1 -VcpkgToolchain "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"

# Simple batch build
.\quick_build.bat
```

---

## Next Steps

Once installed successfully:

1. Read `README.md` for gameplay instructions
2. Check `include/Constants.h` to customize game parameters
3. Play the game and have fun!

---

## System Requirements

**Minimum:**
- OS: Windows 10 (64-bit)
- Processor: Dual-core 2.0 GHz
- Memory: 2 GB RAM
- Graphics: OpenGL 2.0+ compatible
- Storage: 50 MB available space

**Recommended:**
- OS: Windows 11 (64-bit)
- Processor: Quad-core 3.0 GHz
- Memory: 4 GB RAM
- Graphics: Dedicated GPU with OpenGL 3.0+
- Storage: 100 MB available space

---

## Support

If you encounter issues:

1. Check this installation guide
2. Read the troubleshooting section
3. Verify all prerequisites are installed
4. Check CMake and compiler versions

For SFML-specific issues, visit: https://www.sfml-dev.org/
