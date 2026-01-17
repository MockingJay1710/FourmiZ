# Minimum required CMake version
cmake_minimum_required(VERSION 3.28)

# Project name
project(ALGOR_TP3 LANGUAGES CXX)

# set -fPIC (Position Independent Code) to on
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Collect all .cpp files in the current directory
file(GLOB SRC_FILES "src/*.cpp")

# Create the executable
add_executable(main ${SRC_FILES}
        src/monde.cpp
        src/fourmi.cpp)

# Add includes directory
target_include_directories(main PRIVATE include)

# Add X11 library
find_package(X11 REQUIRED)
include_directories(${X11_INCLUDE_DIR})
target_link_libraries(main PRIVATE ${X11_LIBRARIES})

