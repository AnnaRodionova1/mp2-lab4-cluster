#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>

template <typename T>
class TQueue {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n = nullptr) : value(v), next(n) {}
    };
    Node* pFirst;
    Node* pLast;
    int count;
    int maxSize;
public:
    explicit TQueue(int capacity) : pFirst(nullptr), pLast(nullptr), count(0), maxSize(capacity) {
        if (capacity < 1) throw std::invalid_argument("Queue capacity must be > 0");
    }
    ~TQueue() { Clear(); }
    TQueue(const TQueue&) = delete;
    TQueue& operator=(const TQueue&) = delete;

    bool IsEmpty() const { return count == 0; }
    bool IsFull() const { return count >= maxSize; }
    int Size() const { return count; }
    int Capacity() const { return maxSize; }

    bool Push(const T& v) {
        if (IsFull()) return false;
        Node* n = new Node(v);
        if (pLast == nullptr) { pFirst = pLast = n; }
        else { pLast->next = n; pLast = n; }
        count++;
        return true;
    }
    T Pop() {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        Node* n = pFirst;
        T v = n->value;
        pFirst = n->next;
        if (pFirst == nullptr) pLast = nullptr;
        delete n;
        count--;
        return v;
    }
    const T& Front() const {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        return pFirst->value;
    }
    void Clear() {
        while (pFirst != nullptr) {
            Node* n = pFirst;
            pFirst = pFirst->next;
            delete n;
        }
        pLast = nullptr;
        count = 0;
    }
};

#endif