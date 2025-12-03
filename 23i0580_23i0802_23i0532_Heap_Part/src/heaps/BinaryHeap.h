#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

#include <stdexcept>
#include <limits>
#include "../utils/DynamicArray.h"
#include "../utils/HashMap.h"
#include "../utils/Pair.h"

template <typename T>
class BinaryHeap
{
private:
    struct HeapNode
    {
        int vertex;
        T key;

        HeapNode() : vertex(-1), key(T()) {}
        HeapNode(int v, T k) : vertex(v), key(k) {}
    };

    DynamicArray<HeapNode> heap;
    HashMap<int, int> position; // vertex -> heap index

    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }

    void heapifyUp(int i);
    void heapifyDown(int i);
    void swap(int i, int j);

public:
    BinaryHeap() {}

    bool isEmpty() const { return heap.empty(); }
    int size() const { return heap.size(); }

    void insert(int vertex, T key);
    Pair<int, T> extractMin();
    void decreaseKey(int vertex, T newKey);
    bool contains(int vertex) const;
    T getKey(int vertex) const;
    
    // Structural statistics
    int getHeight() const;
    size_t getMemoryUsage() const;

    // Statistics
    long long insertCount = 0;
    long long extractMinCount = 0;
    long long decreaseKeyCount = 0;
};

#include "BinaryHeap.cpp"

#endif // BINARY_HEAP_H
