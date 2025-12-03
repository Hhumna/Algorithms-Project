#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdexcept>

template <typename K, typename V>
class HashMap
{
private:
    struct Node
    {
        K key;
        V value;
        Node *next;

        Node(const K &k, const V &v) : key(k), value(v), next(nullptr) {}
    };

    Node **buckets;
    int bucketCount;
    int elementCount;

    int hash(const K &key) const
    {
        // Simple hash for integer keys
        unsigned int h = static_cast<unsigned int>(key);
        h = ((h >> 16) ^ h) * 0x45d9f3b;
        h = ((h >> 16) ^ h) * 0x45d9f3b;
        h = (h >> 16) ^ h;
        return h % bucketCount;
    }

public:
    HashMap() : bucketCount(1024), elementCount(0)
    {
        buckets = new Node *[bucketCount];
        for (int i = 0; i < bucketCount; i++)
        {
            buckets[i] = nullptr;
        }
    }

    explicit HashMap(int size) : bucketCount(size), elementCount(0)
    {
        buckets = new Node *[bucketCount];
        for (int i = 0; i < bucketCount; i++)
        {
            buckets[i] = nullptr;
        }
    }

    ~HashMap()
    {
        clear();
        delete[] buckets;
    }

    void insert(const K &key, const V &value)
    {
        int index = hash(key);
        Node *current = buckets[index];

        // Check if key already exists
        while (current != nullptr)
        {
            if (current->key == key)
            {
                current->value = value;
                return;
            }
            current = current->next;
        }

        // Insert new node at beginning
        Node *newNode = new Node(key, value);
        newNode->next = buckets[index];
        buckets[index] = newNode;
        elementCount++;
    }

    bool find(const K &key, V &value) const
    {
        int index = hash(key);
        Node *current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                value = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    V &operator[](const K &key)
    {
        int index = hash(key);
        Node *current = buckets[index];

        // Find existing key
        while (current != nullptr)
        {
            if (current->key == key)
            {
                return current->value;
            }
            current = current->next;
        }

        // Key not found, insert with default value
        Node *newNode = new Node(key, V());
        newNode->next = buckets[index];
        buckets[index] = newNode;
        elementCount++;
        return newNode->value;
    }

    // Const lookup that does not insert. Throws if key is not present.
    const V &at(const K &key) const
    {
        int index = hash(key);
        Node *current = buckets[index];
        while (current != nullptr)
        {
            if (current->key == key)
            {
                return current->value;
            }
            current = current->next;
        }
        throw std::out_of_range("HashMap::at - key not found");
    }

    bool contains(const K &key) const
    {
        int index = hash(key);
        Node *current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void erase(const K &key)
    {
        int index = hash(key);
        Node *current = buckets[index];
        Node *prev = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (prev == nullptr)
                {
                    buckets[index] = current->next;
                }
                else
                {
                    prev->next = current->next;
                }
                delete current;
                elementCount--;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    void clear()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            Node *current = buckets[i];
            while (current != nullptr)
            {
                Node *next = current->next;
                delete current;
                current = next;
            }
            buckets[i] = nullptr;
        }
        elementCount = 0;
    }

    int size() const
    {
        return elementCount;
    }

    bool empty() const
    {
        return elementCount == 0;
    }
};

#endif // HASH_MAP_H
