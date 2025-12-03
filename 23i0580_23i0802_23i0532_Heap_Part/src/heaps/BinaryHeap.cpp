#ifndef BINARY_HEAP_CPP
#define BINARY_HEAP_CPP

#include "BinaryHeap.h"

template <typename T>
void BinaryHeap<T>::swap(int i, int j)
{
    position[heap[i].vertex] = j;
    position[heap[j].vertex] = i;
    std::swap(heap[i], heap[j]);
}

template <typename T>
void BinaryHeap<T>::heapifyUp(int i)
{
    while (i > 0 && heap[parent(i)].key > heap[i].key)
    {
        swap(i, parent(i));
        i = parent(i);
    }
}

template <typename T>
void BinaryHeap<T>::heapifyDown(int i)
{
    int minIndex = i;
    int left = leftChild(i);
    int right = rightChild(i);

    if (left < heap.size() && heap[left].key < heap[minIndex].key)
    {
        minIndex = left;
    }
    if (right < heap.size() && heap[right].key < heap[minIndex].key)
    {
        minIndex = right;
    }

    if (minIndex != i)
    {
        swap(i, minIndex);
        heapifyDown(minIndex);
    }
}

template <typename T>
void BinaryHeap<T>::insert(int vertex, T key)
{
    insertCount++;
    heap.push_back(HeapNode(vertex, key));
    int index = heap.size() - 1;
    position[vertex] = index;
    heapifyUp(index);
}

template <typename T>
Pair<int, T> BinaryHeap<T>::extractMin()
{
    extractMinCount++;
    if (heap.empty())
    {
        throw std::runtime_error("Heap is empty");
    }

    Pair<int, T> minElement = makePair(heap[0].vertex, heap[0].key);
    position.erase(heap[0].vertex);

    if (heap.size() > 1)
    {
        heap[0] = heap.back();
        position[heap[0].vertex] = 0;
        heap.pop_back();
        heapifyDown(0);
    }
    else
    {
        heap.pop_back();
    }

    return minElement;
}

template <typename T>
void BinaryHeap<T>::decreaseKey(int vertex, T newKey)
{
    decreaseKeyCount++;
    if (!position.contains(vertex))
    {
        throw std::runtime_error("Vertex not found in heap");
    }

    int index = position[vertex];
    if (newKey > heap[index].key)
    {
        throw std::runtime_error("New key is greater than current key");
    }

    heap[index].key = newKey;
    heapifyUp(index);
}

template <typename T>
bool BinaryHeap<T>::contains(int vertex) const
{
    return position.contains(vertex);
}

template <typename T>
T BinaryHeap<T>::getKey(int vertex) const
{
    if (!position.contains(vertex))
    {
        return std::numeric_limits<T>::max();
    }
    int index = position.at(vertex);
    return heap[index].key;
}

template <typename T>
int BinaryHeap<T>::getHeight() const
{
    if (heap.empty()) return 0;
    // Height of complete binary tree with n nodes is floor(log2(n))
    int n = heap.size();
    int height = 0;
    while (n > 1) {
        n /= 2;
        height++;
    }
    return height;
}

template <typename T>
size_t BinaryHeap<T>::getMemoryUsage() const
{
    // Size of each node + overhead for DynamicArray and HashMap
    size_t nodeSize = sizeof(HeapNode);
    size_t heapArraySize = heap.size() * nodeSize;
    size_t positionMapSize = position.size() * (sizeof(int) + sizeof(int)); // key + value
    return heapArraySize + positionMapSize + sizeof(*this);
}

#endif // BINARY_HEAP_CPP
