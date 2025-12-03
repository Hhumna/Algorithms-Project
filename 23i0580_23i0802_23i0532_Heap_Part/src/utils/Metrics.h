#ifndef METRICS_H
#define METRICS_H

#include <string>
#include <iostream>
#include <iomanip>

struct Metrics {
    std::string heapType;
    std::string datasetName;
    int numVertices;
    int numEdges;
    double executionTime; // milliseconds
    long long insertOperations;
    long long extractMinOperations;
    long long decreaseKeyOperations;
    
    // Structural statistics
    int heapHeight;           // Binary heap
    int numTrees;             // Fibonacci/Hollow heaps
    int maxDegree;            // Fibonacci heap
    long long cascadingCuts;  // Fibonacci heap
    int hollowNodeCount;      // Hollow heap
    size_t memoryBytes;       // All heaps
    
    // Multiple-run statistics
    double avgExecutionTime;
    double stdDeviation;
    int numRuns;
    
    Metrics() : numVertices(0), numEdges(0), executionTime(0.0),
                insertOperations(0), extractMinOperations(0), decreaseKeyOperations(0),
                heapHeight(0), numTrees(0), maxDegree(0), cascadingCuts(0), 
                hollowNodeCount(0), memoryBytes(0),
                avgExecutionTime(0.0), stdDeviation(0.0), numRuns(1) {}
    
    void print() const {
        std::cout << "\n=== Performance Metrics ===" << std::endl;
        std::cout << "Heap Type: " << heapType << std::endl;
        std::cout << "Dataset: " << datasetName << std::endl;
        std::cout << "Graph: " << numVertices << " vertices, " << numEdges << " edges" << std::endl;
        
        if (numRuns > 1) {
            std::cout << "Avg Execution Time (" << numRuns << " runs): " 
                      << std::fixed << std::setprecision(3) 
                      << avgExecutionTime << " ms (±" << stdDeviation << " ms)" << std::endl;
        } else {
            std::cout << "Execution Time: " << std::fixed << std::setprecision(3) 
                      << executionTime << " ms" << std::endl;
        }
        
        std::cout << "Operations:" << std::endl;
        std::cout << "  Insert: " << insertOperations << std::endl;
        std::cout << "  Extract-Min: " << extractMinOperations << std::endl;
        std::cout << "  Decrease-Key: " << decreaseKeyOperations << std::endl;
        
        std::cout << "Structural Statistics:" << std::endl;
        if (heapHeight > 0) {
            std::cout << "  Heap Height: " << heapHeight << std::endl;
        }
        if (numTrees > 0) {
            std::cout << "  Number of Trees: " << numTrees << std::endl;
        }
        if (maxDegree > 0) {
            std::cout << "  Max Degree: " << maxDegree << std::endl;
        }
        if (cascadingCuts > 0) {
            std::cout << "  Cascading Cuts: " << cascadingCuts << std::endl;
        }
        if (hollowNodeCount > 0) {
            std::cout << "  Hollow Nodes: " << hollowNodeCount << std::endl;
        }
        std::cout << "  Memory Usage: " << (memoryBytes / 1024.0) << " KB" << std::endl;
        std::cout << "==========================\n" << std::endl;
    }
    
    std::string toCSV() const {
        return heapType + "," + datasetName + "," + 
               std::to_string(numVertices) + "," + 
               std::to_string(numEdges) + "," + 
               std::to_string(executionTime) + "," + 
               std::to_string(insertOperations) + "," + 
               std::to_string(extractMinOperations) + "," + 
               std::to_string(decreaseKeyOperations);
    }
    
    static std::string getCSVHeader() {
        return "HeapType,Dataset,Vertices,Edges,ExecutionTime(ms),Inserts,ExtractMins,DecreaseKeys";
    }
};

#endif // METRICS_H
