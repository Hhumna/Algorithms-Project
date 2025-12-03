#ifndef HOLLOW_HEAP_CPP
#define HOLLOW_HEAP_CPP

#include "HollowHeap.h"

template<typename T>
HollowHeap<T>::~HollowHeap() {
    if (minNode != nullptr) {
        DynamicArray<Node*> toDelete;
        DynamicArray<Node*> stack;
        stack.push_back(minNode);
        
        while (!stack.empty()) {
            Node* current = stack.back();
            stack.pop_back();
            
            if (current == nullptr) continue;
            
            toDelete.push_back(current);
            
            // Add children
            Node* child = current->child;
            while (child != nullptr) {
                Node* next = child->next;
                stack.push_back(child);
                child = next;
            }
            
            // Add siblings (only for root)
            if (current == minNode) {
                Node* sibling = current->next;
                while (sibling != nullptr && sibling != minNode) {
                    Node* next = sibling->next;
                    stack.push_back(sibling);
                    sibling = next;
                }
            }
        }
        
        for (int i = 0; i < toDelete.size(); i++) {
            delete toDelete[i];
        }
    }
}

template<typename T>
void HollowHeap<T>::insert(int vertex, T key) {
    insertCount++;
    // Create a new non-hollow node (item points to itself)
    Node* node = new Node(vertex, key);
    itemMap[vertex] = node;
    
    if (minNode == nullptr) {
        minNode = node;
    } else {
        // Add to root list
        node->next = minNode->next;
        minNode->next = node;
        
        if (key < minNode->key) {
            minNode = node;
        }
    }
    nodeCount++;
}

template<typename T>
typename HollowHeap<T>::Node* HollowHeap<T>::link(Node* v, Node* w) {
    // Link two trees: make the one with larger key a child of the other
    // This maintains the min-heap property
    if (v->key > w->key) {
        std::swap(v, w);
    }
    addChild(v, w);
    return v;
}

template<typename T>
void HollowHeap<T>::addChild(Node* parent, Node* child) {
    child->next = parent->child;
    parent->child = child;
    parent->rank++;
}

template<typename T>
typename HollowHeap<T>::Node* HollowHeap<T>::doMakeRoot(Node* node) {
    if (node->item != node) {
        // Node is hollow, create new root with same key
        Node* newRoot = new Node(node->vertex, node->key);
        newRoot->rank = node->rank;
        newRoot->child = node->child;
        return newRoot;
    }
    return node;
}

template<typename T>
Pair<int, T> HollowHeap<T>::extractMin() {
    extractMinCount++;
    if (minNode == nullptr) {
        throw std::runtime_error("Heap is empty");
    }
    
    Pair<int, T> result = makePair(minNode->vertex, minNode->key);
    itemMap.erase(minNode->vertex);
    
    // Collect all roots (siblings of minNode)
    DynamicArray<Node*> roots;
    Node* current = minNode->next;
    while (current != nullptr && current != minNode) {
        roots.push_back(current);
        current = current->next;
    }
    
    // Add children of min to roots
    current = minNode->child;
    while (current != nullptr) {
        Node* next = current->next;
        roots.push_back(current);
        current = next;
    }
    
    delete minNode;
    minNode = nullptr;
    nodeCount--;
    
    if (roots.empty()) {
        return result;
    }
    
    // Consolidation using ranked links
    // This merges trees of the same rank and handles hollow nodes
    HashMap<int, Node*> rankMap;
    int maxRank = 0; // Track maximum rank for efficient iteration
    
    for (int i = 0; i < roots.size(); i++) {
        Node* node = roots[i];
        
        // If node is hollow, process its children and delete it
        if (node->isHollow()) {
            Node* child = node->child;
            while (child != nullptr) {
                Node* next = child->next;
                
                // Link children of same rank
                int rank = child->rank;
                while (rankMap.contains(rank)) {
                    Node* other = rankMap[rank];
                    rankMap.erase(rank);
                    child = link(child, other);
                    rank = child->rank;
                }
                rankMap[rank] = child;
                if (rank > maxRank) maxRank = rank;
                
                child = next;
            }
            delete node; // Clean up hollow node
        } else {
            // Non-hollow node: link with others of same rank
            int rank = node->rank;
            while (rankMap.contains(rank)) {
                Node* other = rankMap[rank];
                rankMap.erase(rank);
                node = link(node, other);
                rank = node->rank;
            }
            rankMap[rank] = node;
            if (rank > maxRank) maxRank = rank;
        }
    }
    
    // Rebuild root list and find new minimum
    Node* prevRoot = nullptr;
    Node* firstRoot = nullptr;
    
    // Iterate only through ranks that could exist (0 to maxRank)
    for (int rank = 0; rank <= maxRank; rank++) {
        if (!rankMap.contains(rank)) continue;
        
        Node* root = rankMap[rank];
        root->next = nullptr; // Clear next pointer
        
        // Track first root for circular linking if needed
        if (firstRoot == nullptr) {
            firstRoot = root;
        }
        
        // Update minimum
        if (minNode == nullptr || root->key < minNode->key) {
            minNode = root;
        }
        
        // Link to previous root
        if (prevRoot != nullptr) {
            prevRoot->next = root;
        }
        prevRoot = root;
    }
    
    return result;
}

template<typename T>
void HollowHeap<T>::decreaseKey(int vertex, T newKey) {
    decreaseKeyCount++;
    if (!itemMap.contains(vertex)) {
        throw std::runtime_error("Vertex not found in heap");
    }
    
    Node* item = itemMap[vertex];
    if (newKey > item->key) {
        throw std::runtime_error("New key is greater than current key");
    }
    
    // HOLLOW HEAP KEY INNOVATION:
    // Instead of updating the key in place (which would require restructuring),
    // we create a new node with the decreased key and add it to the root list.
    // The old node becomes "hollow" - it remains in the structure but no longer
    // represents an active item. This achieves O(1) amortized time.
    
    // Create new node with decreased key
    Node* newNode = new Node(vertex, newKey);
    itemMap[vertex] = newNode; // Update mapping to point to new node
    
    // Make old node hollow by redirecting its item pointer
    // A hollow node has item != this
    item->item = newNode;
    newNode->item = newNode; // New node points to itself (non-hollow)
    
    // Add new node to root list (O(1) operation)
    if (minNode == nullptr) {
        minNode = newNode;
    } else {
        newNode->next = minNode->next;
        minNode->next = newNode;
        
        // Update minimum if necessary
        if (newKey < minNode->key) {
            minNode = newNode;
        }
    }
    // Note: The hollow node will be cleaned up during the next extractMin
}

template<typename T>
bool HollowHeap<T>::contains(int vertex) const {
    return itemMap.contains(vertex);
}

template<typename T>
T HollowHeap<T>::getKey(int vertex) const {
    if (!itemMap.contains(vertex)) {
        return std::numeric_limits<T>::max();
    }
    return itemMap[vertex]->key;
}

template<typename T>
int HollowHeap<T>::getNumTrees() const {
    if (minNode == nullptr) return 0;
    
    int count = 0;
    Node* current = minNode;
    do {
        count++;
        current = current->next;
    } while (current != nullptr && current != minNode);
    return count;
}

template<typename T>
int HollowHeap<T>::getHollowNodeCount() const {
    if (minNode == nullptr) return 0;
    
    int hollowCount = 0;
    DynamicArray<Node*> stack;
    DynamicArray<Node*> visited;
    
    // Start with all root nodes
    Node* current = minNode;
    do {
        stack.push_back(current);
        current = current->next;
    } while (current != nullptr && current != minNode);
    
    // Traverse all nodes
    while (!stack.empty()) {
        Node* node = stack.back();
        stack.pop_back();
        
        if (node == nullptr) continue;
        
        // Check if hollow
        if (node->isHollow()) {
            hollowCount++;
        }
        
        // Add children to stack
        Node* child = node->child;
        while (child != nullptr) {
            stack.push_back(child);
            child = child->next;
        }
    }
    
    return hollowCount;
}

template<typename T>
size_t HollowHeap<T>::getMemoryUsage() const {
    // Approximate: each node + overhead
    size_t nodeSize = sizeof(Node);
    size_t totalNodes = nodeCount;
    size_t mapSize = itemMap.size() * (sizeof(int) + sizeof(Node*));
    return (totalNodes * nodeSize) + mapSize + sizeof(*this);
}

#endif // HOLLOW_HEAP_CPP
