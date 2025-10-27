@echo off
echo ========================================
echo    PARCHE SIMPLE PUPIL TRACKER
echo ========================================
echo.

cd /d "C:\Users\Ivan\Documents\AI\WORKPLACE\Oculox_Platform\pupil_tracker_demo\demo_qt6_real\build\Release"

if exist "PupilTrackerDemo.exe" (
    echo ✓ Encontrado PupilTrackerDemo.exe
    echo Iniciando aplicacion...
    start "" "PupilTrackerDemo.exe"
    echo ✓ PupilTracker Demo lanzado exitosamente!
) else (
    echo ❌ ERROR: PupilTrackerDemo.exe no encontrado en:
    echo %CD%
    pause
)