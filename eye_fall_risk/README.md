# EyeFallRisk MVP

A C++17 desktop application for pupil tracking and fall risk assessment.

## Features

- Real-time camera capture
- Pupil detection (simulation mode for MVP)
- Visual stimulus presentation
- Oculomotor metrics analysis
- CSV data export
- Fall risk assessment

## Technologies

- C++17
- Qt6 (Core, Widgets, Gui)
- OpenCV 4.11
- CMake

## Building

### Requirements

- Qt6 installed
- OpenCV 4.11 installed
- CMake 3.16+
- C++17 compatible compiler

### Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Windows with Visual Studio

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

## Usage

1. Run the application
2. Click "Start Test" to begin pupil tracking
3. Follow the red dot with your eyes for 30 seconds
4. Click "Export CSV" to save results

## MVP Limitations

- Currently uses simulation mode for pupil detection
- Basic risk assessment algorithm
- No advanced metrics or visualizations
- Fixed test duration (30 seconds)

## Future Enhancements

- Real OpenCV-based pupil detection
- Advanced oculomotor metrics
- PDF reports with charts
- Configurable test parameters
- Database storage
- Patient management

## License

MIT License - See LICENSE file for details.