cmake_minimum_required(VERSION 3.12)
project(RailwayPlatformAllocationSystem VERSION 1.0.0 LANGUAGES CXX)

# Enforce C++17 Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler Warnings
if(MSVC)
    add_compile_options(/W4 /EHsc)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Header Include Directories
include_directories(include)

# Source Files
set(COMMON_SOURCES
    src/MinHeap.cpp
    src/PlatformManager.cpp
    src/TrainManager.cpp
    src/Utilities.cpp
)

# Main Console Application Executable
add_executable(railway_system
    src/main.cpp
    ${COMMON_SOURCES}
)

# Automated Test Suite Executable
add_executable(test_runner
    tests/test_runner.cpp
    ${COMMON_SOURCES}
)

# Enable CTest
enable_testing()
add_test(NAME ComprehensiveTestSuite COMMAND test_runner)
