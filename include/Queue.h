#ifndef QUEUE_H
#define QUEUE_H

/*
 * ADT: Queue<T> (Singly-linked FIFO container with head & tail pointers)
 *
 * Operations:
 *   enqueue(item)  - Expects: value T. Appends at rear.             Returns: void.   Time: O(1)
 *   dequeue(out)   - Expects: T& out. Removes front item into out.  Returns: bool.   Time: O(1)
 *   peek(out)      - Expects: T& out. Copies front item into out.   Returns: bool.   Time: O(1)
 *   isEmpty()      - Expects: nothing.                              Returns: bool.   Time: O(1)
 *   size()         - Expects: nothing.                              Returns: int.    Time: O(1)
 *   clear()        - Expects: nothing. Releases all nodes.          Returns: void.   Time: O(n)
 *   forEach(fn)    - Expects: callable fn(const T&, int idx).       Returns: void.   Time: O(n)
 */

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}

    ~Queue() {
        clear();
    }

    void enqueue(const T& item) {
        Node* n = new Node(item);
        if (!tail) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        ++count;
    }

    bool dequeue(T& out) {
        if (!head) return false;
        Node* victim = head;
        out = victim->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete victim;
        --count;
        return true;
    }

    bool peek(T& out) const {
        if (!head) return false;
        out = head->data;
        return true;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void clear() {
        while (head) {
            Node* victim = head;
            head = head->next;
            delete victim;
        }
        tail = nullptr;
        count = 0;
    }

    template <typename Func>
    void forEach(Func fn) const {
        Node* curr = head;
        int idx = 0;
        while (curr) {
            fn(curr->data, idx++);
            curr = curr->next;
        }
    }
};

#endif
