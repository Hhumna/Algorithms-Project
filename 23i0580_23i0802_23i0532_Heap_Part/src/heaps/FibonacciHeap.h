#ifndef FIBONACCI_HEAP_H
#define FIBONACCI_HEAP_H

#include <cmath>
#include <limits>
#include <stdexcept>
#include "../utils/DynamicArray.h"
#include "../utils/HashMap.h"
#include "../utils/Pair.h"

template<typename T>
class FibonacciHeap {
private:
    struct Node {
        int vertex;
        T key;
        int degree;
        bool marked;
        Node* parent;
        Node* child;
        Node* left;
        Node* right;
        
        Node(int v, T k) : vertex(v), key(k), degree(0), marked(false),
                           parent(nullptr), child(nullptr), left(this), right(this) {}
    };
    
    Node* minNode;
    int nodeCount;
    HashMap<int, Node*> nodeMap; // vertex -> node pointer
    
    void consolidate();
    void link(Node* y, Node* x);
    void cut(Node* x, Node* y);
    void cascadingCut(Node* y);
    void addToRootList(Node* node);
    void removeFromList(Node* node);
    void destroyTree(Node* node);

public:
    FibonacciHeap() : minNode(nullptr), nodeCount(0) {}
    ~FibonacciHeap();
    
    bool isEmpty() const { return minNode == nullptr; }
    int size() const { return nodeCount; }
    
    void insert(int vertex, T key);
    Pair<int, T> extractMin();
    void decreaseKey(int vertex, T newKey);
    bool contains(int vertex) const;
    T getKey(int vertex) const;
    
    // Structural statistics
    int getNumTrees() const;
    int getMaxDegree() const;
    size_t getMemoryUsage() const;
    
    // Statistics
    long long insertCount = 0;
    long long extractMinCount = 0;
    long long decreaseKeyCount = 0;
    long long cascadingCutCount = 0;  // Track cascading cuts
};

#include "FibonacciHeap.cpp"

#endif // FIBONACCI_HEAP_H
