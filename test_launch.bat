@echo off
echo ==========================================
echo      Testing Oculox Platform Launcher
echo ==========================================
echo.

cd /d "%~dp0"

echo Current directory: %CD%
echo.

echo Starting OculoxPlatform from project root...
start "" "build\Release\OculoxPlatform.exe"

echo.
echo Platform should now launch with correct paths.
echo Debug output will be visible in the console.
echo.
pause