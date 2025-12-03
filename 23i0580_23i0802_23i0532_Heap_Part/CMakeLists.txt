cmake_minimum_required(VERSION 3.10)
project(DijkstraComparison)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags for optimization
if(MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/src)

# Source files for main executable
set(SOURCES
    src/main.cpp
    src/graph/Graph.cpp
)

# Create main executable
add_executable(DijkstraComparison ${SOURCES})

# Dataset generator executable
add_executable(GenerateDatasets generate_datasets.cpp)

# Set output directory
set_target_properties(DijkstraComparison PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}
)

set_target_properties(GenerateDatasets PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}
)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
