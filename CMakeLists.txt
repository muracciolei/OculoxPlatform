cmake_minimum_required(VERSION 3.21)

project(OculoxPlatform VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Enable Qt's automatic MOC, UIC, and RCC processing
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Source files
set(SOURCES
    src/main.cpp
    src/OculoxLauncher.cpp
)

set(HEADERS
    src/OculoxLauncher.h
)

# Create the executable
add_executable(OculoxPlatform ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(OculoxPlatform 
    Qt6::Core 
    Qt6::Widgets
)

# Set target properties
set_target_properties(OculoxPlatform PROPERTIES
    WIN32_EXECUTABLE TRUE
    OUTPUT_NAME "OculoxPlatform"
)

# Install configuration
if(WIN32)
    install(TARGETS OculoxPlatform
        RUNTIME DESTINATION .
    )
endif()

# Copy Qt dependencies (Windows only)
if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS ${Qt6_DIR}/../../../bin)
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET OculoxPlatform POST_BUILD
            COMMAND ${WINDEPLOYQT_EXECUTABLE} $<TARGET_FILE:OculoxPlatform>
            COMMENT "Deploying Qt libraries"
        )
    endif()
endif()