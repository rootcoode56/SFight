@echo off
echo ========================================
echo Shadow Fight Quick Build
echo ========================================
echo.

REM Check if build directory exists
if not exist build (
    echo Creating build directory...
    mkdir build
)

cd build

REM Configure and build
echo Configuring CMake...
cmake ..
if %errorlevel% neq 0 (
    echo.
    echo CMake configuration failed!
    echo Make sure SFML is installed.
    pause
    exit /b 1
)

echo.
echo Building...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo.
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo Executable location: build\Release\ShadowFight.exe
echo.
echo Press any key to run the game...
pause >nul

cd Release
ShadowFight.exe
