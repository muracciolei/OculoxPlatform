@echo off
echo Building EyeFallRisk...

if not exist build mkdir build
cd build

cmake .. -G "Visual Studio 17 2022" -A x64 -DQt6_DIR="C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6" -DCMAKE_TOOLCHAIN_FILE="C:\vcpkg\scripts\buildsystems\vcpkg.cmake"
if errorlevel 1 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

cmake --build . --config Release
if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

echo Build completed successfully!
echo Executable location: build\Release\EyeFallRisk.exe

pause