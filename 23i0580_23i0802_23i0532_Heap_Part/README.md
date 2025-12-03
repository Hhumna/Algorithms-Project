# Dijkstra's Algorithm: Heap Performance Comparison

A comprehensive C++ project comparing the performance of three different heap data structures (Binary Heap, Fibonacci Heap, and Hollow Heap) in the context of Dijkstra's shortest path algorithm.

## 📋 Project Overview

This project implements and benchmarks three heap data structures:

- **Binary Heap**: Classic array-based min-heap with O(log n) operations
- **Fibonacci Heap**: Advanced heap with O(1) amortized insert and decrease-key
- **Hollow Heap**: State-of-the-art heap structure (Elmasry et al., 2015) with O(1) decrease-key

Each heap is used to implement Dijkstra's algorithm, and performance metrics are collected across different graph sizes and densities.

## 🏗️ Project Structure

```
project/
├── src/
│   ├── heaps/              # Heap implementations
│   │   ├── BinaryHeap.h
│   │   ├── BinaryHeap.cpp
│   │   ├── FibonacciHeap.h
│   │   ├── FibonacciHeap.cpp
│   │   ├── HollowHeap.h
│   │   └── HollowHeap.cpp
│   ├── graph/              # Graph data structure
│   │   ├── Graph.h
│   │   └── Graph.cpp
│   ├── dijkstra/           # Dijkstra's algorithm
│   │   ├── Dijkstra.h
│   │   └── Dijkstra.cpp
│   ├── utils/              # Utilities
│   │   ├── Timer.h         # High-resolution timer
│   │   ├── Metrics.h       # Performance metrics
│   │   └── FileIO.h        # File I/O utilities
│   └── main.cpp            # Main driver program
├── data/                   # Graph datasets
│   ├── dataset1.txt        # Small sparse graph (100 vertices)
│   ├── dataset2.txt        # Medium graph (1000 vertices)
│   └── dataset3.txt        # Large graph (10000 vertices)
├── output/                 # Results directory
│   └── results.txt         # Performance comparison results
├── CMakeLists.txt          # Build configuration
└── README.md               # This file
```

## 🔧 Building the Project

### Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.10 or higher

### Build Instructions

#### On Windows (PowerShell):

```powershell
# Create build directory
cmake -B build

# Build the project
cmake --build build --config Release

# Generate datasets (if needed)
.\build\Release\GenerateDatasets.exe

# Run the benchmark
.\build\Release\DijkstraComparison.exe
```

#### On Linux/Mac:

```bash
# Create build directory
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build the project
cmake --build build

# Generate datasets (if needed)
./GenerateDatasets

# Run the benchmark
./DijkstraComparison
```

## 📊 Dataset Format

Graph files use the following format:

```
<num_vertices> <num_edges>
<from> <to> <weight>
<from> <to> <weight>
...
```

Example:
```
4 5
0 1 4.5
0 2 2.3
1 2 1.8
1 3 6.2
2 3 3.1
```

## 🎯 Running the Benchmark

Simply execute the compiled program:

```bash
./DijkstraComparison
```

The program will:
1. Load each dataset from the `data/` directory
2. Run Dijkstra's algorithm with each heap type
3. Collect performance metrics (execution time, operation counts)
4. Display results to console
5. Save detailed results to `output/results.txt`

## 📈 Understanding Results

The output includes:

- **Execution Time**: Total time to run Dijkstra's algorithm (milliseconds)
- **Insert Operations**: Number of heap insertions
- **Extract-Min Operations**: Number of minimum extractions
- **Decrease-Key Operations**: Number of key decreases

### Expected Performance Characteristics

| Heap Type | Insert | Extract-Min | Decrease-Key |
|-----------|--------|-------------|--------------|
| Binary Heap | O(log n) | O(log n) | O(log n) |
| Fibonacci Heap | O(1)* | O(log n)* | O(1)* |
| Hollow Heap | O(1) | O(log n)* | O(1) |

*Amortized complexity

### Performance Insights

- **Binary Heap**: Simple, cache-friendly, good for small to medium graphs
- **Fibonacci Heap**: Better theoretical complexity, overhead for small graphs
- **Hollow Heap**: Best amortized complexity, competitive in practice

## 🧪 Customizing Datasets

To create custom datasets, you can:

1. **Manually create** a text file following the dataset format
2. **Use the generator**: Modify `generate_datasets.cpp` and rebuild
3. **Write your own**: Any program that outputs the correct format

## 📚 References

- **Binary Heap**: Williams, J. W. J. (1964). "Algorithm 232 - Heapsort"
- **Fibonacci Heap**: Fredman, M. L., & Tarjan, R. E. (1987). "Fibonacci heaps and their uses in improved network optimization algorithms"
- **Hollow Heap**: Elmasry, A., Jensen, C., & Katajainen, J. (2015). "Multipartite priority queues"

## 🔬 Algorithm Complexity

Dijkstra's algorithm complexity with different heaps:

- **Binary Heap**: O((V + E) log V)
- **Fibonacci Heap**: O(E + V log V)
- **Hollow Heap**: O(E + V log V)

Where V = number of vertices, E = number of edges

## 📝 License

This project is created for educational and research purposes.

## 👥 Contributing

Feel free to:
- Add new heap implementations
- Optimize existing code
- Add more comprehensive benchmarks
- Improve documentation

## 🐛 Troubleshooting

### Build Issues

- Ensure C++17 support is available
- Check CMake version (3.10+)
- Verify all source files are present

### Runtime Issues

- Ensure datasets exist in `data/` directory
- Check file permissions for `output/` directory
- Verify dataset format is correct

## 📧 Contact

For questions or suggestions, please open an issue or submit a pull request.

---

**Happy Benchmarking! 🚀**
