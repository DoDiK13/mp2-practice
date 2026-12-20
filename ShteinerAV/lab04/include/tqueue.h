#pragma once
#include <stdexcept>


template <typename T>
class TQueue {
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
    TQueue(int _size) : size(_size), count(0), hi(-1), li(0) {
        if (size <= 0) throw std::invalid_argument("Size must be positive");
        pMem = new T[size];
    }

    TQueue(const TQueue<T>& tmp) : size(tmp.size), count(tmp.count), li(0), hi(tmp.count - 1) {
        pMem = new T[size];
        for (int i = 0; i < count; ++i) {
            int srcIndex = (tmp.li + i) % tmp.size;
            pMem[i] = tmp.pMem[srcIndex];
        }
        if (count == 0) hi = -1;
    }

    TQueue(TQueue<T>&& tmp) noexcept : size(tmp.size), count(tmp.count), hi(tmp.hi), li(tmp.li), pMem(tmp.pMem) {
        tmp.pMem = nullptr;
        tmp.size = 0;
        tmp.count = 0;
        tmp.hi = -1;
        tmp.li = 0;
    }
    ~TQueue() {
        delete[] pMem;
    }

    const TQueue& operator=(const TQueue<T>& tmp) {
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

    int getCount() const { return count; }

    int getSize()  const { return size; }

    bool operator==(const TQueue<T>& other) const {
        if (count != other.count || size != other.size) return false;
        for (int i = 0; i < count; ++i) {
            if (pMem[(li + i) % size] != other.pMem[(other.li + i) % other.size])
                return false;
        }
        return true;
    }

    bool operator!=(const TQueue<T>& other) const {
        return !(*this == other);
    }
};
