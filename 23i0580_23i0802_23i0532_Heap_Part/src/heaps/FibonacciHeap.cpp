#ifndef FIBONACCI_HEAP_CPP
#define FIBONACCI_HEAP_CPP

#include "FibonacciHeap.h"

template<typename T>
FibonacciHeap<T>::~FibonacciHeap() {
    if (minNode != nullptr) {
        DynamicArray<Node*> roots;
        Node* current = minNode;
        do {
            roots.push_back(current);
            current = current->right;
        } while (current != minNode);
        
        for (int i = 0; i < roots.size(); i++) {
            destroyTree(roots[i]);
        }
    }
}

template<typename T>
void FibonacciHeap<T>::destroyTree(Node* node) {
    if (node == nullptr) return;
    
    if (node->child != nullptr) {
        DynamicArray<Node*> children;
        Node* current = node->child;
        do {
            children.push_back(current);
            current = current->right;
        } while (current != node->child);
        
        for (int i = 0; i < children.size(); i++) {
            destroyTree(children[i]);
        }
    }
    delete node;
}

template<typename T>
void FibonacciHeap<T>::insert(int vertex, T key) {
    insertCount++;
    Node* node = new Node(vertex, key);
    nodeMap[vertex] = node;
    
    if (minNode == nullptr) {
        minNode = node;
    } else {
        // Add to root list
        node->left = minNode;
        node->right = minNode->right;
        minNode->right->left = node;
        minNode->right = node;
        
        if (key < minNode->key) {
            minNode = node;
        }
    }
    nodeCount++;
}

template<typename T>
void FibonacciHeap<T>::removeFromList(Node* node) {
    node->left->right = node->right;
    node->right->left = node->left;
}

template<typename T>
void FibonacciHeap<T>::link(Node* y, Node* x) {
    // Remove y from root list
    removeFromList(y);
    
    // Make y a child of x
    y->parent = x;
    if (x->child == nullptr) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->left = x->child;
        y->right = x->child->right;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
    y->marked = false;
}

template<typename T>
void FibonacciHeap<T>::consolidate() {
    int maxDegree = static_cast<int>(std::log2(nodeCount)) + 1;
    DynamicArray<Node*> degreeTable;
    degreeTable.resizeArray(maxDegree + 1);
    for (int i = 0; i <= maxDegree; i++) {
        degreeTable[i] = nullptr;
    }
    
    // Collect all root nodes
    DynamicArray<Node*> rootList;
    Node* current = minNode;
    if (current != nullptr) {
        do {
            rootList.push_back(current);
            current = current->right;
        } while (current != minNode);
    }
    
    // Consolidate
    for (int i = 0; i < rootList.size(); i++) {
        Node* w = rootList[i];
        Node* x = w;
        int d = x->degree;
        while (degreeTable[d] != nullptr) {
            Node* y = degreeTable[d];
            if (x->key > y->key) {
                std::swap(x, y);
            }
            link(y, x);
            degreeTable[d] = nullptr;
            d++;
        }
        degreeTable[d] = x;
    }
    
    // Rebuild root list and find new minimum
    minNode = nullptr;
    for (int i = 0; i < degreeTable.size(); i++) {
        Node* node = degreeTable[i];
        if (node != nullptr) {
            if (minNode == nullptr) {
                minNode = node;
                node->left = node;
                node->right = node;
            } else {
                node->left = minNode;
                node->right = minNode->right;
                minNode->right->left = node;
                minNode->right = node;
                if (node->key < minNode->key) {
                    minNode = node;
                }
            }
        }
    }
}

template<typename T>
Pair<int, T> FibonacciHeap<T>::extractMin() {
    extractMinCount++;
    if (minNode == nullptr) {
        throw std::runtime_error("Heap is empty");
    }
    
    Node* z = minNode;
    Pair<int, T> result = makePair(z->vertex, z->key);
    
    // Add all children to root list
    if (z->child != nullptr) {
        DynamicArray<Node*> children;
        Node* current = z->child;
        do {
            children.push_back(current);
            current = current->right;
        } while (current != z->child);
        
        for (int i = 0; i < children.size(); i++) {
            Node* child = children[i];
            child->parent = nullptr;
            child->marked = false;
            // Add to root list
            child->left = minNode;
            child->right = minNode->right;
            minNode->right->left = child;
            minNode->right = child;
        }
    }
    
    // Remove min from root list
    removeFromList(z);
    
    if (z == z->right) {
        minNode = nullptr;
    } else {
        minNode = z->right;
        consolidate();
    }
    
    nodeCount--;
    nodeMap.erase(z->vertex);
    delete z;
    
    return result;
}

template<typename T>
void FibonacciHeap<T>::cut(Node* x, Node* y) {
    // Remove x from child list of y
    if (x->right == x) {
        y->child = nullptr;
    } else {
        if (y->child == x) {
            y->child = x->right;
        }
        removeFromList(x);
    }
    y->degree--;
    
    // Add x to root list
    x->parent = nullptr;
    x->marked = false;
    x->left = minNode;
    x->right = minNode->right;
    minNode->right->left = x;
    minNode->right = x;
}

template<typename T>
void FibonacciHeap<T>::cascadingCut(Node* y) {
    Node* z = y->parent;
    if (z != nullptr) {
        if (!y->marked) {
            y->marked = true;
        } else {
            cut(y, z);
            cascadingCutCount++;  // Track cascading cuts
            cascadingCut(z);
        }
    }
}

template<typename T>
void FibonacciHeap<T>::decreaseKey(int vertex, T newKey) {
    decreaseKeyCount++;
    if (!nodeMap.contains(vertex)) {
        throw std::runtime_error("Vertex not found in heap");
    }
    
    Node* x = nodeMap[vertex];
    if (newKey > x->key) {
        throw std::runtime_error("New key is greater than current key");
    }
    
    x->key = newKey;
    Node* y = x->parent;
    
    if (y != nullptr && x->key < y->key) {
        cut(x, y);
        cascadingCut(y);
    }
    
    if (x->key < minNode->key) {
        minNode = x;
    }
}

template<typename T>
bool FibonacciHeap<T>::contains(int vertex) const {
    return nodeMap.contains(vertex);
}

template<typename T>
T FibonacciHeap<T>::getKey(int vertex) const {
    if (!nodeMap.contains(vertex)) {
        return std::numeric_limits<T>::max();
    }
    return nodeMap[vertex]->key;
}

template<typename T>
int FibonacciHeap<T>::getNumTrees() const {
    if (minNode == nullptr) return 0;
    
    int count = 0;
    Node* current = minNode;
    do {
        count++;
        current = current->right;
    } while (current != minNode);
    return count;
}

template<typename T>
int FibonacciHeap<T>::getMaxDegree() const {
    if (minNode == nullptr) return 0;
    
    int maxDeg = 0;
    Node* current = minNode;
    do {
        if (current->degree > maxDeg) {
            maxDeg = current->degree;
        }
        current = current->right;
    } while (current != minNode);
    return maxDeg;
}

template<typename T>
size_t FibonacciHeap<T>::getMemoryUsage() const {
    // Approximate: each node + overhead
    size_t nodeSize = sizeof(Node);
    size_t totalNodes = nodeCount;
    size_t mapSize = nodeMap.size() * (sizeof(int) + sizeof(Node*));
    return (totalNodes * nodeSize) + mapSize + sizeof(*this);
}

#endif // FIBONACCI_HEAP_CPP
