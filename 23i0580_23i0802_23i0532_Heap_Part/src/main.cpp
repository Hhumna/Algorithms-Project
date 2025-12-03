#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include "heaps/BinaryHeap.h"
#include "heaps/FibonacciHeap.h"
#include "heaps/HollowHeap.h"
#include "graph/Graph.h"
#include "dijkstra/Dijkstra.h"
#include "utils/Timer.h"
#include "utils/Metrics.h"
#include "utils/DynamicArray.h"
#include "utils/Pair.h"
#include "utils/RandomGenerator.h"

// Helper function to find minimum of two integers
int min(int a, int b) {
    return (a < b) ? a : b;
}

// Specialized version to capture heap statistics
template<typename HeapType>
Metrics runBenchmarkWithStats(const std::string& heapName, const std::string& datasetPath, int sourceVertex = 0) {
    Metrics metrics;
    metrics.heapType = heapName;
    
    size_t lastSlash = datasetPath.find_last_of("/\\");
    metrics.datasetName = (lastSlash != std::string::npos) ? 
                          datasetPath.substr(lastSlash + 1) : datasetPath;
    
    try {
        Graph graph = Graph::loadFromFile(datasetPath);
        metrics.numVertices = graph.getNumVertices();
        metrics.numEdges = graph.getNumEdges();
        
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << "Dataset: " << metrics.datasetName << " | Heap: " << heapName << std::endl;
        std::cout << std::string(60, '=') << std::endl;
        graph.printStats();
        
        // Create heap and run algorithm
        HeapType heap;
        DynamicArray<double> distances;
        DynamicArray<int> predecessors;
        distances.resizeArray(graph.getNumVertices());
        predecessors.resizeArray(graph.getNumVertices());
        
        for (int i = 0; i < graph.getNumVertices(); i++) {
            distances[i] = std::numeric_limits<double>::infinity();
            predecessors[i] = -1;
        }
        
        Timer timer;
        timer.start();
        
        // Dijkstra's algorithm with heap statistics tracking
        distances[sourceVertex] = 0.0;
        heap.insert(sourceVertex, 0.0);
        
        while (!heap.isEmpty()) {
            Pair<int, double> result = heap.extractMin();
            int u = result.first;
            double dist = result.second;
            
            if (dist > distances[u]) {
                continue;
            }
            
            const DynamicArray<Graph::Edge>& neighbors = graph.getNeighbors(u);
            for (int i = 0; i < neighbors.size(); i++) {
                const Graph::Edge& edge = neighbors[i];
                int v = edge.to;
                double weight = edge.weight;
                double newDist = distances[u] + weight;
                
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    predecessors[v] = u;
                    
                    if (heap.contains(v)) {
                        heap.decreaseKey(v, newDist);
                    } else {
                        heap.insert(v, newDist);
                    }
                }
            }
        }
        
        timer.stop();
        
        metrics.executionTime = timer.getElapsedMilliseconds();
        metrics.insertOperations = heap.insertCount;
        metrics.extractMinOperations = heap.extractMinCount;
        metrics.decreaseKeyOperations = heap.decreaseKeyCount;
        
        // Collect structural statistics
        metrics.memoryBytes = heap.getMemoryUsage();
        
        // Type-specific statistics (will be set based on heap type)
        // Binary Heap specific
        if (heapName == "BinaryHeap") {
            metrics.heapHeight = heap.getHeight();
        }
        // Fibonacci Heap specific  
        else if (heapName == "FibonacciHeap") {
            metrics.numTrees = heap.getNumTrees();
            metrics.maxDegree = heap.getMaxDegree();
            metrics.cascadingCuts = heap.cascadingCutCount;
        }
        // Hollow Heap specific
        else if (heapName == "HollowHeap") {
            metrics.numTrees = heap.getNumTrees();
            metrics.hollowNodeCount = heap.getHollowNodeCount();
        }
        
        metrics.print();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return metrics;
}

// Multiple-run averaging for more accurate results
template<typename HeapType>
Metrics runMultipleTrials(const std::string& heapName, const std::string& datasetPath, int numRuns = 3) {
    std::cout << "\nRunning " << numRuns << " trials for " << heapName << "..." << std::endl;
    
    DynamicArray<double> times;
    Metrics finalMetrics;
    
    for (int i = 0; i < numRuns; i++) {
        std::cout << "  Trial " << (i + 1) << "/" << numRuns << "..." << std::endl;
        Metrics m = runBenchmarkWithStats<HeapType>(heapName, datasetPath);
        times.push_back(m.executionTime);
        
        // Keep the last run's full metrics
        if (i == numRuns - 1) {
            finalMetrics = m;
        }
    }
    
    // Calculate average execution time
    double sum = 0;
    for (int i = 0; i < times.size(); i++) {
        sum += times[i];
    }
    finalMetrics.avgExecutionTime = sum / times.size();
    
    // Calculate standard deviation
    double variance = 0;
    for (int i = 0; i < times.size(); i++) {
        double diff = times[i] - finalMetrics.avgExecutionTime;
        variance += diff * diff;
    }
    finalMetrics.stdDeviation = 0;
    if (times.size() > 1) {
        // Use sqrt approximation
        double var = variance / times.size();
        // Simple sqrt approximation using Newton's method
        if (var > 0) {
            double x = var;
            for (int iter = 0; iter < 10; iter++) {
                x = (x + var / x) / 2.0;
            }
            finalMetrics.stdDeviation = x;
        }
    }
    finalMetrics.numRuns = numRuns;
    
    return finalMetrics;
}

// Experiment B: Random Operation Profiling
template<typename HeapType>
Metrics runRandomOperationProfiling(const std::string& heapName, int numOps = 100000) {
    Metrics metrics;
    metrics.heapType = heapName;
    metrics.datasetName = "Random Operations";
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "Experiment B: Random Operation Profiling" << std::endl;
    std::cout << "Heap: " << heapName << " | Operations: " << numOps << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    RandomGenerator rng(42); // Fixed seed for reproducibility
    HeapType heap;
    
    // Operation mix: 40% insert, 30% extract-min, 30% decrease-key
    int numInserts = (int)(numOps * 0.4);
    int numExtractMins = (int)(numOps * 0.3);
    int numDecreaseKeys = numOps - numInserts - numExtractMins;
    
    DynamicArray<int> insertedVertices; // Track inserted vertices for decrease-key
    
    Timer timer;
    timer.start();
    
    int opsCompleted = 0;
    
    // Phase 1: Inserts (40%)
    for (int i = 0; i < numInserts; i++) {
        int vertex = rng.nextInt(0, 999999);
        double key = rng.nextDouble(0.0, 10000.0);
        heap.insert(vertex, key);
        insertedVertices.push_back(vertex);
        opsCompleted++;
    }
    
    // Phase 2: Interleaved extract-mins and decrease-keys
    for (int i = 0; i < numExtractMins || i < numDecreaseKeys; i++) {
        // Extract-min
        if (i < numExtractMins && !heap.isEmpty()) {
            heap.extractMin();
            opsCompleted++;
        }
        
        // Decrease-key
        if (i < numDecreaseKeys && insertedVertices.size() > 0) {
            int idx = rng.nextInt(0, insertedVertices.size() - 1);
            int vertex = insertedVertices[idx];
            if (heap.contains(vertex)) {
                double currentKey = heap.getKey(vertex);
                double newKey = rng.nextDouble(0.0, currentKey);
                if (newKey < currentKey) {
                    heap.decreaseKey(vertex, newKey);
                }
            }
            opsCompleted++;
        }
    }
    
    timer.stop();
    
    metrics.executionTime = timer.getElapsedMilliseconds();
    metrics.insertOperations = heap.insertCount;
    metrics.extractMinOperations = heap.extractMinCount;
    metrics.decreaseKeyOperations = heap.decreaseKeyCount;
    metrics.numVertices = numOps;
    metrics.numEdges = 0;
    
    // Collect structural statistics
    metrics.memoryBytes = heap.getMemoryUsage();
    
    if (heapName == "BinaryHeap") {
        metrics.heapHeight = heap.getHeight();
    }
    else if (heapName == "FibonacciHeap") {
        metrics.numTrees = heap.getNumTrees();
        metrics.maxDegree = heap.getMaxDegree();
        metrics.cascadingCuts = heap.cascadingCutCount;
    }
    else if (heapName == "HollowHeap") {
        metrics.numTrees = heap.getNumTrees();
        metrics.hollowNodeCount = heap.getHollowNodeCount();
    }
    
    std::cout << "\nCompleted " << opsCompleted << " operations" << std::endl;
    std::cout << "Execution Time: " << std::fixed << std::setprecision(3) 
              << metrics.executionTime << " ms" << std::endl;
    std::cout << "Operations: Insert=" << metrics.insertOperations 
              << ", ExtractMin=" << metrics.extractMinOperations
              << ", DecreaseKey=" << metrics.decreaseKeyOperations << std::endl;
    
    return metrics;
}


int main() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║   Dijkstra's Algorithm: Heap Performance Comparison        ║\n";
    std::cout << "║   Comparing Binary, Fibonacci, and Hollow Heaps            ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    std::cout << std::endl;
    
    // Experiment selection
    std::cout << "Select Experiment:\n";
    std::cout << "  1. Experiment A: Static Routing (Dijkstra)\n";
    std::cout << "  2. Experiment B: Random Operation Profiling\n";
    std::cout << "Select experiment (1-2): ";
    
    int expChoice;
    std::cin >> expChoice;
    
    // Store metrics in a simple array (max 3 heaps)
    Metrics allMetrics[3];
    int metricsCount = 0;
    std::string selectedDataset = "Random Operations";
    
    if (expChoice == 1) {
        // Experiment A: Static Routing
        std::cout << "\n--- Experiment A: Static Routing ---\n";
        
        // Display available datasets
        std::cout << "Available Datasets:\n";
        std::cout << "  1. Chongqing Road Network\n";
        std::cout << "  2. Hongkong Road Network\n";
        std::cout << "  3. Shanghai Road Network\n";
        std::cout << "\nSelect dataset (1-3): ";
        
        int choice;
        std::cin >> choice;
        
        switch(choice) {
            case 1: selectedDataset = "data/Chongqing.road-d"; break;
            case 2: selectedDataset = "data/Hongkong.road-d"; break;
            case 3: selectedDataset = "data/Shanghai.road-d"; break;
            default:
                std::cout << "Invalid choice. Using Chongqing dataset.\n";
                selectedDataset = "data/Chongqing.road-d";
                break;
        }
        
        std::cout << "\n" << std::string(70, '#') << std::endl;
        std::cout << "Processing: " << selectedDataset << std::endl;
        std::cout << std::string(70, '#') << "\n" << std::endl;
        
        // Run with Binary Heap (3 trials for averaging)
        allMetrics[metricsCount++] = runMultipleTrials<BinaryHeap<double>>("BinaryHeap", selectedDataset, 3);
        
        // Run with Fibonacci Heap (3 trials for averaging)
        allMetrics[metricsCount++] = runMultipleTrials<FibonacciHeap<double>>("FibonacciHeap", selectedDataset, 3);
        
        // Run with Hollow Heap (3 trials for averaging)
        allMetrics[metricsCount++] = runMultipleTrials<HollowHeap<double>>("HollowHeap", selectedDataset, 3);
        
    } else if (expChoice == 2) {
        // Experiment B: Random Operation Profiling
        std::cout << "\n--- Experiment B: Random Operation Profiling ---\n";
        std::cout << "Generating 100,000 random operations...\n";
        std::cout << "Mix: 40% Insert, 30% Extract-Min, 30% Decrease-Key\n";
        
        // Run with Binary Heap
        allMetrics[metricsCount++] = runRandomOperationProfiling<BinaryHeap<double>>("BinaryHeap", 100000);
        
        // Run with Fibonacci Heap
        allMetrics[metricsCount++] = runRandomOperationProfiling<FibonacciHeap<double>>("FibonacciHeap", 100000);
        
        // Run with Hollow Heap
        allMetrics[metricsCount++] = runRandomOperationProfiling<HollowHeap<double>>("HollowHeap", 100000);
        
    } else {
        std::cout << "Invalid experiment choice. Exiting.\n";
        return 1;
    }
    
    // Write results to file
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "Writing results to output/results.txt..." << std::endl;
    
    try {
        std::ofstream outFile("output/results.txt");
        if (!outFile.is_open()) {
            throw std::runtime_error("Could not open output file");
        }
        
        // Write header
        outFile << "=================================================================\n";
        outFile << "Dijkstra's Algorithm - Heap Performance Comparison Results\n";
        outFile << "=================================================================\n\n";
        outFile << "Dataset: " << selectedDataset << "\n\n";
        
        // Write table header
        outFile << std::left << std::setw(15) << "Heap Type"
                << std::right << std::setw(12) << "Vertices"
                << std::setw(12) << "Edges"
                << std::setw(15) << "Time (ms)"
                << std::setw(12) << "Inserts"
                << std::setw(15) << "ExtractMins"
                << std::setw(15) << "DecreaseKeys" << "\n";
        outFile << std::string(96, '-') << "\n";
        
        // Write data
        for (int i = 0; i < metricsCount; i++) {
            outFile << std::left << std::setw(15) << allMetrics[i].heapType
                    << std::right << std::setw(12) << allMetrics[i].numVertices
                    << std::setw(12) << allMetrics[i].numEdges
                    << std::setw(15) << std::fixed << std::setprecision(3) << allMetrics[i].executionTime
                    << std::setw(12) << allMetrics[i].insertOperations
                    << std::setw(15) << allMetrics[i].extractMinOperations
                    << std::setw(15) << allMetrics[i].decreaseKeyOperations << "\n";
        }
        
        outFile << "\n=================================================================\n";
        outFile.close();
        
        std::cout << "Results saved successfully!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error writing results: " << e.what() << std::endl;
    }
    
    // Print summary comparison
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "SUMMARY: Execution Time Comparison (ms)" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    for (int i = 0; i < metricsCount; i++) {
        std::cout << "  " << std::left << std::setw(20) << allMetrics[i].heapType 
                  << ": " << std::fixed << std::setprecision(3);
        if (allMetrics[i].numRuns > 1) {
            std::cout << allMetrics[i].avgExecutionTime << " ms (avg of " 
                      << allMetrics[i].numRuns << " runs)" << std::endl;
        } else {
            std::cout << allMetrics[i].executionTime << " ms" << std::endl;
        }
    }
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "Benchmark completed!" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;
    
    return 0;
}
