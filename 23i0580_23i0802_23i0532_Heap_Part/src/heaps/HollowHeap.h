#ifndef HOLLOW_HEAP_H
#define HOLLOW_HEAP_H

#include <limits>
#include <stdexcept>
#include "../utils/DynamicArray.h"
#include "../utils/HashMap.h"
#include "../utils/Pair.h"

template<typename T>
class HollowHeap {
private:
    struct Node {
        int vertex;
        T key;
        Node* child;      // First child in child list
        Node* next;       // Next sibling in same level
        Node* item;       // Points to the actual item node (for hollow nodes)
                          // If item == this, node is non-hollow (active)
                          // If item != this, node is hollow (deleted logically)
        int rank;         // Number of children (used for linking)
        
        Node(int v, T k) : vertex(v), key(k), child(nullptr), 
                           next(nullptr), item(this), rank(0) {}
        
        // A node is hollow if its item pointer doesn't point to itself
        bool isHollow() const { return item != this; }
    };
    
    Node* minNode;
    int nodeCount;
    HashMap<int, Node*> itemMap; // vertex -> item pointer
    
    Node* link(Node* v, Node* w);
    void addChild(Node* parent, Node* child);
    void destroyTree(Node* node);
    Node* doMakeRoot(Node* node);

public:
    HollowHeap() : minNode(nullptr), nodeCount(0) {}
    ~HollowHeap();
    
    bool isEmpty() const { return minNode == nullptr; }
    int size() const { return nodeCount; }
    
    void insert(int vertex, T key);
    Pair<int, T> extractMin();
    void decreaseKey(int vertex, T newKey);
    bool contains(int vertex) const;
    T getKey(int vertex) const;
    
    // Structural statistics
    int getNumTrees() const;
    int getHollowNodeCount() const;
    size_t getMemoryUsage() const;
    
    // Statistics
    long long insertCount = 0;
    long long extractMinCount = 0;
    long long decreaseKeyCount = 0;
};

#include "HollowHeap.cpp"

#endif // HOLLOW_HEAP_H
