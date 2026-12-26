
cmake_minimum_required(VERSION 3.20)

project(YogaFanMonitor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    Qml
    Quick
)

qt_standard_project_setup(REQUIRES 6.8)

# Samostatná desktopová aplikácia
qt_add_executable(YogaFanMonitor
    src/main.cpp
    src/FanReader.cpp
    src/FanMonitor.cpp
    include/FanReader.h
    include/FanMonitor.h
)

target_include_directories(YogaFanMonitor PRIVATE include)

target_link_libraries(YogaFanMonitor PRIVATE
    Qt6::Widgets
    Qt6::Qml
    Qt6::Quick
)

# QML modul pre Plasma widget
qt_add_qml_module(FanMonitorModule
    URI YogaFanMonitor.FanMonitor
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/YogaFanMonitor/FanMonitor"
    SOURCES
        src/FanReader.cpp
        src/FanMonitor.cpp
        include/FanReader.h
        include/FanMonitor.h
)

set_target_properties(FanMonitorModuleplugin PROPERTIES
    BUILD_RPATH_USE_ORIGIN TRUE
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "$ORIGIN"
)

target_include_directories(FanMonitorModule PRIVATE include)

target_link_libraries(FanMonitorModule PRIVATE
    Qt6::Qml
)
