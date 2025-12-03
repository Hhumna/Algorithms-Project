#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "../utils/DynamicArray.h"

class Graph
{
public:
    struct Edge
    {
        int to;
        double weight;

        Edge() : to(-1), weight(0.0) {}
        Edge(int t, double w) : to(t), weight(w) {}
    };

private:
    int numVertices;
    int numEdges;
    DynamicArray<DynamicArray<Edge>> adjList;

public:
    Graph(int vertices);

    void addEdge(int from, int to, double weight);
    const DynamicArray<Edge> &getNeighbors(int vertex) const;
    int getNumVertices() const { return numVertices; }
    int getNumEdges() const { return numEdges; }

    // Load graph from file
    static Graph loadFromFile(const std::string &filename);

    // Graph statistics
    void printStats() const;
};

#endif // GRAPH_H
