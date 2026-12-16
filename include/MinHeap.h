#ifndef MINHEAP_H
#define MINHEAP_H

#include "Models.h"

/*
 * ADT: MinHeap<T, Less> (Dynamic array-backed binary min-heap)
 * Used in M5 (Dijkstra shortest path, Prim MST) and M6 (Huffman tree construction).
 *
 * Operations:
 *   insert(item)   - Expects: value T. Inserts and sifts up.        Returns: void.   Time: O(log n) amortized
 *   extractMin(out)- Expects: T& out. Removes smallest element.     Returns: bool.   Time: O(log n)
 *   peekMin(out)   - Expects: T& out. Reads smallest element.       Returns: bool.   Time: O(1)
 *   isEmpty()      - Expects: nothing.                              Returns: bool.   Time: O(1)
 *   size()         - Expects: nothing.                              Returns: int.    Time: O(1)
 *   clear()        - Expects: nothing. Resets count to 0.           Returns: void.   Time: O(1)
 */

template <typename T, typename Less>
class MinHeap {
private:
    T* buf;
    int cap;
    int len;
    Less lessThan;

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void grow() {
        int newCap = (cap == 0) ? 16 : cap * 2;
        T* next = new T[newCap];
        for (int i = 0; i < len; ++i) {
            next[i] = buf[i];
        }
        delete[] buf;
        buf = next;
        cap = newCap;
    }

    void siftUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (lessThan(buf[idx], buf[parent])) {
                swapItems(buf[idx], buf[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < len && lessThan(buf[left], buf[smallest])) {
                smallest = left;
            }
            if (right < len && lessThan(buf[right], buf[smallest])) {
                smallest = right;
            }
            if (smallest != idx) {
                swapItems(buf[idx], buf[smallest]);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    explicit MinHeap(int initialCap = 32, Less cmp = Less())
        : buf(nullptr), cap(initialCap), len(0), lessThan(cmp) {
        if (cap < 4) cap = 4;
        buf = new T[cap];
    }

    ~MinHeap() {
        delete[] buf;
    }

    void insert(const T& item) {
        if (len == cap) grow();
        buf[len] = item;
        siftUp(len);
        ++len;
    }

    bool extractMin(T& out) {
        if (len == 0) return false;
        out = buf[0];
        --len;
        if (len > 0) {
            buf[0] = buf[len];
            siftDown(0);
        }
        return true;
    }

    bool peekMin(T& out) const {
        if (len == 0) return false;
        out = buf[0];
        return true;
    }

    bool isEmpty() const {
        return len == 0;
    }

    int size() const {
        return len;
    }

    void clear() {
        len = 0;
    }
};

#endif
