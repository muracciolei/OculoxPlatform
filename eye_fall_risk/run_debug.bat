@echo off
echo Starting EyeFallRisk with debug output...
cd /d "%~dp0build\Release"

if not exist "EyeFallRisk.exe" (
    echo EyeFallRisk.exe not found!
    echo Please build the project first using build.bat
    pause
    exit /b 1
)

echo Running EyeFallRisk with console output...
echo ============================================
EyeFallRisk.exe
echo ============================================
echo Application closed.
pause