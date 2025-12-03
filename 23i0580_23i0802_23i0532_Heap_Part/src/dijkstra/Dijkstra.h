#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "../graph/Graph.h"
#include "../utils/DynamicArray.h"
#include <limits>

template<typename HeapType>
class Dijkstra {
private:
    const Graph& graph;
    DynamicArray<double> distances;
    DynamicArray<int> predecessors;
    int sourceVertex;
    
public:
    Dijkstra(const Graph& g) : graph(g), sourceVertex(-1) {}
    
    void run(int source);
    
    double getDistance(int vertex) const;
    DynamicArray<int> getPath(int destination) const;
    const DynamicArray<double>& getAllDistances() const { return distances; }
    
    // Get heap statistics
    long long getInsertCount(const HeapType& heap) const { return heap.insertCount; }
    long long getExtractMinCount(const HeapType& heap) const { return heap.extractMinCount; }
    long long getDecreaseKeyCount(const HeapType& heap) const { return heap.decreaseKeyCount; }
};

#include "Dijkstra.cpp"

#endif // DIJKSTRA_H
