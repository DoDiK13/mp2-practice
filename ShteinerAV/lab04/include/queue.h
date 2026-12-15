#pragma once
#include <stdexcept>


template <typename T>
class Queue {
private:
    int size;
    int count;
    int hi; 
    int li; 
    T* pMem;

    int getNextIndex(int index) const {
        return (index + 1) % size;
    }

public:
    explicit Queue(int _size) : size(_size), count(0), hi(-1), li(0) {
        if (size <= 0) throw std::invalid_argument("Size must be positive");
        pMem = new T[size];
    }

    Queue(const Queue<T>& tmp) : size(tmp.size), count(tmp.count), li(0), hi(tmp.count - 1) {
        pMem = new T[size];
        for (int i = 0; i < count; ++i) {
            int srcIndex = (tmp.li + i) % tmp.size;
            pMem[i] = tmp.pMem[srcIndex];
        }
        if (count == 0) hi = -1;
    }

    Queue(Queue<T>&& tmp) noexcept : size(tmp.size), count(tmp.count), hi(tmp.hi), li(tmp.li), pMem(tmp.pMem) {
        tmp.pMem = nullptr;
        tmp.size = 0;
        tmp.count = 0;
        tmp.hi = -1;
        tmp.li = 0;
    }
    ~Queue() {
        delete[] pMem;
    }

    const Queue& operator=(const Queue<T>& tmp) {
        if (this == &tmp) return *this;
        
        if (size != tmp.size) {
            delete[] pMem;          
            size = tmp.size;
            pMem = new T[size];
        }

        count = tmp.count;

        li = 0;
        hi = (isEmpty()) ? -1 : count - 1;
        for (int i = 0; i < count; i++) {
            pMem[i] = tmp.pMem[(tmp.li + i) % size];
        }
        return *this;

    }

    bool isFull() const {
        return count == size;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void push(const T& elem) {
        if (isFull()) throw std::out_of_range("Queue is full");

        if (isEmpty()) {
            hi = 0;
            li = 0;
        }
        else {
            hi = getNextIndex(hi);
        }

        pMem[hi] = elem;
        count++;
    }

    T pop() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");

        T tmp = pMem[li]; 
        li = getNextIndex(li);
        count--;

        if (isEmpty()) {
            li = 0;
            hi = -1;
        }

        return tmp;
    }
};
