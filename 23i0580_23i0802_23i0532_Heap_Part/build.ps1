# Build script for Windows (requires C++ compiler)
# This script attempts to build the project using available compilers

Write-Host "Dijkstra Heap Comparison - Build Script" -ForegroundColor Cyan
Write-Host "=========================================" -ForegroundColor Cyan
Write-Host ""

# Check for CMake
if (Get-Command cmake -ErrorAction SilentlyContinue) {
    Write-Host "Found CMake, using CMake build..." -ForegroundColor Green
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release
    
    Write-Host "`nGenerating datasets..." -ForegroundColor Yellow
    .\build\Release\GenerateDatasets.exe
    
    Write-Host "`nRunning benchmark..." -ForegroundColor Yellow
    .\build\Release\DijkstraComparison.exe
}
# Check for g++
elseif (Get-Command g++ -ErrorAction SilentlyContinue) {
    Write-Host "Found g++, compiling..." -ForegroundColor Green
    
    # Compile dataset generator
    Write-Host "Compiling dataset generator..." -ForegroundColor Yellow
    g++ -std=c++17 -O3 -o GenerateDatasets.exe generate_datasets.cpp
    
    # Compile main program
    Write-Host "Compiling main program..." -ForegroundColor Yellow
    g++ -std=c++17 -O3 -Isrc -o DijkstraComparison.exe src/main.cpp src/graph/Graph.cpp
    
    Write-Host "`nGenerating datasets..." -ForegroundColor Yellow
    .\GenerateDatasets.exe
    
    Write-Host "`nRunning benchmark..." -ForegroundColor Yellow
    .\DijkstraComparison.exe
}
# Check for MSVC (cl)
elseif (Get-Command cl -ErrorAction SilentlyContinue) {
    Write-Host "Found MSVC, compiling..." -ForegroundColor Green
    
    # Compile dataset generator
    Write-Host "Compiling dataset generator..." -ForegroundColor Yellow
    cl /EHsc /O2 /std:c++17 /Fe:GenerateDatasets.exe generate_datasets.cpp
    
    # Compile main program
    Write-Host "Compiling main program..." -ForegroundColor Yellow
    cl /EHsc /O2 /std:c++17 /Isrc /Fe:DijkstraComparison.exe src/main.cpp src/graph/Graph.cpp
    
    Write-Host "`nGenerating datasets..." -ForegroundColor Yellow
    .\GenerateDatasets.exe
    
    Write-Host "`nRunning benchmark..." -ForegroundColor Yellow
    .\DijkstraComparison.exe
}
else {
    Write-Host "ERROR: No C++ compiler found!" -ForegroundColor Red
    Write-Host ""
    Write-Host "Please install one of the following:" -ForegroundColor Yellow
    Write-Host "  - CMake + Visual Studio Build Tools" -ForegroundColor White
    Write-Host "  - MinGW-w64 (g++)" -ForegroundColor White
    Write-Host "  - Visual Studio with C++ support" -ForegroundColor White
    Write-Host ""
    Write-Host "After installation, run this script again." -ForegroundColor Yellow
    exit 1
}

Write-Host "`nBuild complete!" -ForegroundColor Green
