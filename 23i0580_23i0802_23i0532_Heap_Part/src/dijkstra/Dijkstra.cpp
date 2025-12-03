#ifndef DIJKSTRA_CPP
#define DIJKSTRA_CPP

#include "Dijkstra.h"

template<typename HeapType>
void Dijkstra<HeapType>::run(int source) {
    sourceVertex = source;
    int n = graph.getNumVertices();
    
    distances.resizeArray(n);
    predecessors.resizeArray(n);
    for (int i = 0; i < n; i++) {
        distances[i] = std::numeric_limits<double>::infinity();
        predecessors[i] = -1;
    }
    
    HeapType heap;
    distances[source] = 0.0;
    heap.insert(source, 0.0);
    
    while (!heap.isEmpty()) {
        Pair<int, double> result = heap.extractMin();
        int u = result.first;
        double dist = result.second;
        
        // Skip if we've already found a better path
        if (dist > distances[u]) {
            continue;
        }
        
        // Relax all edges from u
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
}

template<typename HeapType>
double Dijkstra<HeapType>::getDistance(int vertex) const {
    if (vertex < 0 || vertex >= distances.size()) {
        return std::numeric_limits<double>::infinity();
    }
    return distances[vertex];
}

template<typename HeapType>
DynamicArray<int> Dijkstra<HeapType>::getPath(int destination) const {
    DynamicArray<int> path;
    
    if (destination < 0 || destination >= predecessors.size() || 
        distances[destination] == std::numeric_limits<double>::infinity()) {
        return path; // No path exists
    }
    
    int current = destination;
    while (current != -1) {
        path.push_back(current);
        current = predecessors[current];
    }
    
    // Manual reverse since we don't have std::reverse
    for (int i = 0; i < path.size() / 2; i++) {
        int temp = path[i];
        path[i] = path[path.size() - 1 - i];
        path[path.size() - 1 - i] = temp;
    }
    return path;
}

#endif // DIJKSTRA_CPP
