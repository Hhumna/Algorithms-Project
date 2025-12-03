#!/bin/bash
# Build script for Linux/Mac

echo "Dijkstra Heap Comparison - Build Script"
echo "========================================"
echo ""

# Check for CMake
if command -v cmake &> /dev/null; then
    echo "Found CMake, using CMake build..."
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    
    echo ""
    echo "Generating datasets..."
    ./GenerateDatasets
    
    echo ""
    echo "Running benchmark..."
    ./DijkstraComparison
# Check for g++
elif command -v g++ &> /dev/null; then
    echo "Found g++, compiling..."
    
    # Compile dataset generator
    echo "Compiling dataset generator..."
    g++ -std=c++17 -O3 -o GenerateDatasets generate_datasets.cpp
    
    # Compile main program
    echo "Compiling main program..."
    g++ -std=c++17 -O3 -Isrc -o DijkstraComparison src/main.cpp src/graph/Graph.cpp
    
    echo ""
    echo "Generating datasets..."
    ./GenerateDatasets
    
    echo ""
    echo "Running benchmark..."
    ./DijkstraComparison
else
    echo "ERROR: No C++ compiler found!"
    echo ""
    echo "Please install g++ or CMake and try again."
    echo "  Ubuntu/Debian: sudo apt-get install g++ cmake"
    echo "  macOS: xcode-select --install"
    exit 1
fi

echo ""
echo "Build complete!"
