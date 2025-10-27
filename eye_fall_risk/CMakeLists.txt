cmake_minimum_required(VERSION 3.16)
project(EyeFallRisk)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 and OpenCV
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)
find_package(opencv REQUIRED)

# Set Qt6 to use automatic MOC
set(CMAKE_AUTOMOC ON)

# Include directories
include_directories(${OpenCV_INCLUDE_DIRS})

# Collect all source files
file(GLOB SOURCES 
    "src/*.cpp"
    "src/*.h"
)

# Add executable
add_executable(EyeFallRisk ${SOURCES})

# Link libraries
target_link_libraries(EyeFallRisk 
    Qt6::Core 
    Qt6::Widgets 
    Qt6::Gui 
    ${OpenCV_LIBS}
)

# Set executable properties
set_target_properties(EyeFallRisk PROPERTIES
    WIN32_EXECUTABLE FALSE  # Changed to FALSE to enable console output
    MACOSX_BUNDLE TRUE
)

# Copy OpenCV DLLs on Windows (if needed)
if(WIN32)
    # This will copy OpenCV DLLs to the output directory
    get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(QT_WINDEPLOYQT_EXECUTABLE ${QT_QMAKE_EXECUTABLE} PATH)
    set(QT_WINDEPLOYQT_EXECUTABLE "${QT_WINDEPLOYQT_EXECUTABLE}/windeployqt.exe")
    
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_custom_command(TARGET EyeFallRisk POST_BUILD
            COMMAND ${QT_WINDEPLOYQT_EXECUTABLE} --debug $<TARGET_FILE:EyeFallRisk>
            COMMENT "Deploying Qt6 libraries")
    else()
        add_custom_command(TARGET EyeFallRisk POST_BUILD
            COMMAND ${QT_WINDEPLOYQT_EXECUTABLE} --release $<TARGET_FILE:EyeFallRisk>
            COMMENT "Deploying Qt6 libraries")
    endif()
endif()