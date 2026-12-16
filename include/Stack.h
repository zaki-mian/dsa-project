#ifndef STACK_H
#define STACK_H

/*
 * ADT: Stack<T> (Singly-linked LIFO container)
 *
 * Operations:
 *   push(item)     - Expects: value of type T. Inserts at top.      Returns: void.   Time: O(1)
 *   pop(out)       - Expects: reference T& out. Removes top item.   Returns: bool.   Time: O(1)
 *   peek(out)      - Expects: reference T& out. Reads top item.     Returns: bool.   Time: O(1)
 *   isEmpty()      - Expects: nothing.                              Returns: bool.   Time: O(1)
 *   size()         - Expects: nothing.                              Returns: int.    Time: O(1)
 *   clear()        - Expects: nothing. Frees all nodes.             Returns: void.   Time: O(n)
 */

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };

    Node* topNode;
    int count;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

public:
    Stack() : topNode(nullptr), count(0) {}

    ~Stack() {
        clear();
    }

    void push(const T& item) {
        topNode = new Node(item, topNode);
        ++count;
    }

    bool pop(T& out) {
        if (!topNode) return false;
        Node* victim = topNode;
        out = victim->data;
        topNode = victim->next;
        delete victim;
        --count;
        return true;
    }

    bool peek(T& out) const {
        if (!topNode) return false;
        out = topNode->data;
        return true;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    int size() const {
        return count;
    }

    void clear() {
        while (topNode) {
            Node* victim = topNode;
            topNode = topNode->next;
            delete victim;
        }
        count = 0;
    }
};

#endif
