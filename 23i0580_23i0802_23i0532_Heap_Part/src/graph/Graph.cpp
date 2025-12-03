#include "Graph.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

Graph::Graph(int vertices) : numVertices(vertices), numEdges(0) {
    adjList.resizeArray(vertices);
}

void Graph::addEdge(int from, int to, double weight) {
    if (from < 0 || from >= numVertices || to < 0 || to >= numVertices) {
        throw std::out_of_range("Vertex index out of range");
    }
    adjList[from].push_back(Edge(to, weight));
    numEdges++;
}

const DynamicArray<Graph::Edge>& Graph::getNeighbors(int vertex) const {
    if (vertex < 0 || vertex >= numVertices) {
        throw std::out_of_range("Vertex index out of range");
    }
    return adjList[vertex];
}

Graph Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    
    int vertices = 0;
    int edges = 0;
    int maxVertex = -1;
    
    // First pass: read comments and find max vertex ID
    DynamicArray<std::string> edgeLines;
    std::string line;
    
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty()) continue;
        
        // Check for comment lines
        if (line[0] == '#') {
            // Try to extract vertex and edge count from comments
            // Format: "# this road network has X vertices and Y edges"
            size_t hasPos = line.find(" has ");
            if (hasPos != std::string::npos) {
                size_t verticesPos = line.find(" vertices");
                size_t edgesPos = line.find(" edges");
                if (verticesPos != std::string::npos && edgesPos != std::string::npos) {
                    // Extract numbers
                    std::string numStr;
                    for (size_t i = hasPos + 5; i < line.length(); i++) {
                        if (line[i] >= '0' && line[i] <= '9') {
                            numStr += line[i];
                        } else if (!numStr.empty()) {
                            vertices = std::stoi(numStr);
                            numStr.clear();
                        }
                        if (i > verticesPos && !numStr.empty()) {
                            edges = std::stoi(numStr);
                            break;
                        }
                    }
                }
            }
            continue;
        }
        
        // Store edge line for second pass
        edgeLines.push_back(line);
    }
    
    file.close();
    
    // If we didn't find vertex count in comments, scan edges to find max vertex
    if (vertices == 0) {
        for (int i = 0; i < edgeLines.size(); i++) {
            std::istringstream iss(edgeLines[i]);
            int from, to;
            double weight;
            if (iss >> from >> to >> weight) {
                if (from > maxVertex) maxVertex = from;
                if (to > maxVertex) maxVertex = to;
            }
        }
        vertices = maxVertex + 1;
    }
    
    if (vertices <= 0) {
        throw std::runtime_error("Invalid graph: no vertices found");
    }
    
    Graph graph(vertices);
    
    // Second pass: add edges
    for (int i = 0; i < edgeLines.size(); i++) {
        std::istringstream iss(edgeLines[i]);
        int from, to;
        double weight;
        
        if (iss >> from >> to >> weight) {
            if (from >= 0 && from < vertices && to >= 0 && to < vertices) {
                graph.addEdge(from, to, weight);
            }
        }
    }
    
    return graph;
}

void Graph::printStats() const {
    std::cout << "Graph Statistics:" << std::endl;
    std::cout << "  Vertices: " << numVertices << std::endl;
    std::cout << "  Edges: " << numEdges << std::endl;
    std::cout << "  Avg Degree: " << (numVertices > 0 ? (double)numEdges / numVertices : 0) << std::endl;
}
