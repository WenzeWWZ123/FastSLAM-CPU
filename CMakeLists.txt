cmake_minimum_required(VERSION 3.10)
project(MySLAMProject)

set(CMAKE_CXX_STANDARD 17)

# Use vcpkg toolchain file for dependency integration
set(CMAKE_TOOLCHAIN_FILE "V:/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

# Find required packages
find_package(fmt CONFIG REQUIRED)
find_package(OpenCV REQUIRED)

add_executable(MySLAMProject main.cpp)

# Link libraries
target_link_libraries(MySLAMProject PRIVATE fmt::fmt ${OpenCV_LIBS})

# Include OpenCV headers
target_include_directories(MySLAMProject PRIVATE ${OpenCV_INCLUDE_DIRS})
