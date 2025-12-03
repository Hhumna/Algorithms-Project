#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdexcept>
#include <cstring>

template<typename T>
class DynamicArray {
private:
    T* data;
    int capacity;
    int length;
    
    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i < length; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }
    
public:
    DynamicArray() : data(nullptr), capacity(0), length(0) {}
    
    explicit DynamicArray(int initialCapacity) : capacity(initialCapacity), length(0) {
        data = new T[capacity];
    }
    
    ~DynamicArray() {
        delete[] data;
    }
    
    // Copy constructor
    DynamicArray(const DynamicArray& other) : capacity(other.capacity), length(other.length) {
        data = new T[capacity];
        for (int i = 0; i < length; i++) {
            data[i] = other.data[i];
        }
    }
    
    // Assignment operator
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            length = other.length;
            data = new T[capacity];
            for (int i = 0; i < length; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    void push_back(const T& value) {
        if (length >= capacity) {
            int newCapacity = (capacity == 0) ? 1 : capacity * 2;
            resize(newCapacity);
        }
        data[length++] = value;
    }
    
    void pop_back() {
        if (length > 0) {
            length--;
        }
    }
    
    T& operator[](int index) {
        return data[index];
    }
    
    const T& operator[](int index) const {
        return data[index];
    }
    
    T& back() {
        return data[length - 1];
    }
    
    const T& back() const {
        return data[length - 1];
    }
    
    int size() const {
        return length;
    }
    
    bool empty() const {
        return length == 0;
    }
    
    void clear() {
        length = 0;
    }
    
    void resizeArray(int newSize) {
        if (newSize > capacity) {
            resize(newSize);
        }
        length = newSize;
    }
    
    // Iterator support (simple pointer-based)
    T* begin() { return data; }
    T* end() { return data + length; }
    const T* begin() const { return data; }
    const T* end() const { return data + length; }
};

#endif // DYNAMIC_ARRAY_H
