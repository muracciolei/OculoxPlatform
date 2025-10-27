@echo off
echo Running EyeFallRisk...

cd /d "%~dp0build\Release"

if not exist "EyeFallRisk.exe" (
    echo EyeFallRisk.exe not found!
    echo Please build the project first using build.bat
    pause
    exit /b 1
)

echo Starting EyeFallRisk application...
start EyeFallRisk.exe

echo Application started successfully!
timeout /t 3