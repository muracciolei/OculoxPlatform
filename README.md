# 🔬 Oculox Platform

**Advanced Eye Tracking & Analysis Suite**  
*Developed by Ivan Muracciole for Oculox, Oct. 2025*

## Overview

Oculox Platform is a unified launcher that provides access to two comprehensive eye tracking applications:

- **📹 Pupil Tracker Demo**: Real-time pupil tracking with camera integration
- **⚖️ EyeFallRisk Analysis**: Advanced fall risk assessment through eye movement analysis

## Features

### 🎯 **Unified Interface**
- Central launcher with modern dark theme
- Easy application switching
- Process management for launched applications

### 📹 **Pupil Tracker Demo**
- Real-time camera integration with OpenCV 4.11.0
- Fullscreen interface with expandable camera view
- Pupil detection simulation and analysis
- Data export capabilities
- Calibration tools for accurate measurements

### ⚖️ **EyeFallRisk Analysis**
- Comprehensive fall risk assessment
- Professional eye tracking algorithms
- Advanced reporting and data visualization
- Clinical-grade analysis tools

## Quick Start

### Prerequisites
- Windows 10/11 (x64)
- Qt 6.9.3 or higher
- OpenCV 4.11.0 (for Pupil Tracker Demo)
- Visual Studio 2022 (for compilation)

### Running the Platform

1. **Launch the Platform**:
   ```
   OculoxPlatform.exe
   ```

2. **Select Application**:
   - Click **"📹 Pupil Tracker Demo"** for real-time pupil tracking
   - Click **"⚖️ EyeFallRisk Analysis"** for fall risk assessment

3. **Controls**:
   - **ESC**: Exit any application
   - **❌ Exit**: Close the platform

## Architecture

```
Oculox_Platform/
├── src/                          # Platform launcher source
│   ├── main.cpp                  # Application entry point
│   ├── OculoxLauncher.h         # Launcher interface header
│   └── OculoxLauncher.cpp       # Launcher implementation
├── pupil_tracker_demo/          # Pupil Tracker Demo project
├── eye_fall_risk/               # EyeFallRisk project
└── build/                       # Compiled binaries
    └── Release/
        ├── OculoxPlatform.exe   # Main launcher
        └── [Qt dependencies]
```

## Building from Source

### 1. Build the Platform Launcher
```bash
cd Oculox_Platform
mkdir build && cd build
cmake -DQt6_DIR="C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6" ..
cmake --build . --config Release
```

### 2. Build Sub-applications

#### Pupil Tracker Demo
```bash
cd pupil_tracker_demo
mkdir build && cd build
cmake -DQt6_DIR="C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6" ..
cmake --build . --config Release
```

#### EyeFallRisk
```bash
cd eye_fall_risk
mkdir build && cd build
cmake -DQt6_DIR="C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6" ..
cmake --build . --config Release
```

## Technical Specifications

### System Requirements
- **OS**: Windows 10/11 (64-bit)
- **Memory**: 4GB RAM minimum, 8GB recommended
- **Camera**: USB camera (for Pupil Tracker Demo)
- **Display**: 1920x1080 minimum resolution

### Dependencies
- **Qt6**: Core, Widgets, GUI modules
- **OpenCV**: 4.11.0 (for image processing)
- **Visual C++ Redistributable**: 2022 or newer

### Performance
- **Real-time processing**: 30 FPS camera capture
- **Response time**: < 50ms for pupil detection
- **Memory usage**: ~200MB per application

## User Interface

### Platform Launcher
- **Window size**: 500x400 pixels (fixed)
- **Position**: Centered on screen
- **Theme**: Modern dark gradient design
- **Controls**: Large, accessible buttons with hover effects

### Pupil Tracker Demo
- **Mode**: Fullscreen
- **Layout**: Three-panel (Controls | Camera | Logs)
- **Camera**: Expandable view up to 760x570 pixels
- **Exit**: ESC key or Exit button

### EyeFallRisk
- **Mode**: Fullscreen
- **Interface**: Professional clinical layout
- **Features**: Advanced analysis tools
- **Export**: Comprehensive reporting system

## Data Management

### Export Formats
- **CSV**: Measurement data with timestamps
- **Reports**: Comprehensive analysis results
- **Configuration**: Application settings backup

### Storage Locations
- **Data**: User Documents/Oculox/
- **Settings**: Application data directories
- **Logs**: Temporary application logs

## Troubleshooting

### Common Issues

**Q: Applications won't launch**
A: Ensure all executables are compiled and located in their respective build/Release directories.

**Q: Camera not detected**
A: Check camera permissions and ensure no other applications are using the camera.

**Q: Qt libraries missing**
A: Run windeployqt or ensure Qt runtime is in system PATH.

### Support

For technical support or questions:
- Contact: Ivan Muracciole
- Organization: Oculox
- Date: October 2025

## Version History

- **v1.0.0** (Oct 2025): Initial platform release
  - Unified launcher interface
  - Pupil Tracker Demo integration
  - EyeFallRisk integration
  - Modern dark theme design

---

**© 2025 Oculox. Developed by Ivan Muracciole for Oculox, Oct. 2025**