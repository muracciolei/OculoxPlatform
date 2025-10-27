@echo off
echo ==========================================
echo    Oculox Platform Build Script
echo    Developed by Ivan Muracciole for Oculox
echo    October 2025
echo ==========================================
echo.

set QT_DIR=C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6
set BUILD_CONFIG=Release

echo [1/4] Building Platform Launcher...
echo.
cd /d "%~dp0"
if not exist "build" mkdir build
cd build
cmake -DQt6_DIR="%QT_DIR%" ..
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed for Platform Launcher
    pause
    exit /b 1
)

cmake --build . --config %BUILD_CONFIG%
if %errorlevel% neq 0 (
    echo ERROR: Build failed for Platform Launcher
    pause
    exit /b 1
)
echo Platform Launcher built successfully!
echo.

echo [2/4] Building Pupil Tracker Demo...
echo.
cd /d "%~dp0\pupil_tracker_demo"
if not exist "build" mkdir build
cd build
cmake -DQt6_DIR="%QT_DIR%" ..
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed for Pupil Tracker Demo
    pause
    exit /b 1
)

cmake --build . --config %BUILD_CONFIG%
if %errorlevel% neq 0 (
    echo ERROR: Build failed for Pupil Tracker Demo
    pause
    exit /b 1
)
echo Pupil Tracker Demo built successfully!
echo.

echo [3/4] Building EyeFallRisk...
echo.
cd /d "%~dp0\eye_fall_risk"
if not exist "build" mkdir build
cd build
cmake -DQt6_DIR="%QT_DIR%" ..
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed for EyeFallRisk
    pause
    exit /b 1
)

cmake --build . --config %BUILD_CONFIG%
if %errorlevel% neq 0 (
    echo ERROR: Build failed for EyeFallRisk
    pause
    exit /b 1
)
echo EyeFallRisk built successfully!
echo.

echo [4/4] Build Summary
echo ==========================================
echo ✓ Platform Launcher: build\Release\OculoxPlatform.exe
echo ✓ Pupil Tracker Demo: pupil_tracker_demo\build\Release\PupilTrackerDemo.exe
echo ✓ EyeFallRisk: eye_fall_risk\build\Release\EyeFallRisk.exe
echo.
echo All components built successfully!
echo.
echo To run the platform:
echo   cd build\Release
echo   OculoxPlatform.exe
echo.
echo ==========================================

pause