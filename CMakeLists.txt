cmake_minimum_required(VERSION 3.16)
project(VoleGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Works with Qt 6 or Qt 5
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# The simulator (core) lives in ../src . We reuse everything except its console main and Menu.
set(CORE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../src)
file(GLOB CORE_SRC ${CORE_DIR}/*.cpp)
list(FILTER CORE_SRC EXCLUDE REGEX ".*/(main|Menu)\\.cpp$")

add_executable(VoleGUI main.cpp MainWindow.cpp MainWindow.h Theme.h ${CORE_SRC})
target_include_directories(VoleGUI PRIVATE ${CORE_DIR})
target_link_libraries(VoleGUI PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)