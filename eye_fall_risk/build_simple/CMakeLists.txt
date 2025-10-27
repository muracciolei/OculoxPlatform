cmake_minimum_required(VERSION 3.16)
project(SimpleTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 only
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

# Set Qt6 to use automatic MOC
set(CMAKE_AUTOMOC ON)

# Simple test executable
add_executable(SimpleTest simple_test.cpp)

# Link only Qt6 libraries
target_link_libraries(SimpleTest 
    Qt6::Core 
    Qt6::Widgets 
    Qt6::Gui 
)

# Set executable properties for console output
set_target_properties(SimpleTest PROPERTIES
    WIN32_EXECUTABLE FALSE
)

# Copy OpenCV DLLs on Windows (if needed)
if(WIN32)
    get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(QT_WINDEPLOYQT_EXECUTABLE ${QT_QMAKE_EXECUTABLE} PATH)
    set(QT_WINDEPLOYQT_EXECUTABLE "${QT_WINDEPLOYQT_EXECUTABLE}/windeployqt.exe")
    
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_custom_command(TARGET SimpleTest POST_BUILD
            COMMAND ${QT_WINDEPLOYQT_EXECUTABLE} --debug $<TARGET_FILE:SimpleTest>
            COMMENT "Deploying Qt6 libraries")
    else()
        add_custom_command(TARGET SimpleTest POST_BUILD
            COMMAND ${QT_WINDEPLOYQT_EXECUTABLE} --release $<TARGET_FILE:SimpleTest>
            COMMENT "Deploying Qt6 libraries")
    endif()
endif()