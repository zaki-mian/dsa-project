#ifndef LOOKUP_ENGINE_H
#define LOOKUP_ENGINE_H

#include "Models.h"
#include "StudentList.h"

/*
 * Module M3: Fast Lookup (Linear Search, Iterative/Recursive Binary Search, and 3 Hash Tables)
 *
 * Search Operations:
 *   linearSearch(arr, n, id, out, comps)          - Sequential scan.          Time: O(n)
 *   binarySearchIterative(arr, n, id, out, comps) - Requires ID-sorted arr.   Time: O(log n), Space: O(1)
 *   binarySearchRecursive(arr, n, id, out, comps) - Requires ID-sorted arr.   Time: O(log n), Space: O(log n)
 *
 * Hash Table ADTs (ChainingHashTable, OpenAddressingHashTable [Linear Probing / Double Hashing]):
 *   insert(student, probesOut)  - Inserts by student.id.    Avg Time: O(1), Worst: O(n)
 *   search(id, out, probesOut)  - Finds student by ID.      Avg Time: O(1), Worst: O(n)
 *   remove(id)                  - Deletes key (tombstone).  Avg Time: O(1), Worst: O(n)
 */

struct HashMetrics {
    int tableSize;
    int itemCount;
    int collisions;       // Inserts where the primary hash slot was already occupied
    int totalInsertProbes;// Sum of slot/node checks performed across all inserts
    int maxProbeLength;   // Worst single-insert probe count

    HashMetrics()
        : tableSize(0), itemCount(0), collisions(0), totalInsertProbes(0), maxProbeLength(0) {}
};

class ChainingHashTable {
private:
    struct Node {
        Student data;
        Node* next;
        Node(const Student& s, Node* n) : data(s), next(n) {}
    };

    Node** buckets;
    int cap;
    int count;
    HashMetrics metrics;

    ChainingHashTable(const ChainingHashTable&) = delete;
    ChainingHashTable& operator=(const ChainingHashTable&) = delete;

    int hash(int key) const {
        int m = key % cap;
        return (m < 0) ? (m + cap) : m;
    }

public:
    explicit ChainingHashTable(int tableSize = 41);
    ~ChainingHashTable();

    bool insert(const Student& s, int* probesOut = nullptr);
    bool search(int id, Student& out, int* probesOut = nullptr) const;
    bool remove(int id);
    void clear();

    int size() const { return count; }
    int capacity() const { return cap; }
    HashMetrics getMetrics() const { return metrics; }
};

enum ProbingMode {
    PROBE_LINEAR = 0,
    PROBE_DOUBLE_HASH = 1
};

class OpenAddressingHashTable {
private:
    enum SlotState {
        SLOT_EMPTY = 0,
        SLOT_OCCUPIED = 1,
        SLOT_DELETED = 2
    };

    struct Slot {
        Student data;
        SlotState state;
        Slot() : data(), state(SLOT_EMPTY) {}
    };

    Slot* table;
    int cap;
    int secondPrime;
    int count;
    ProbingMode mode;
    HashMetrics metrics;

    OpenAddressingHashTable(const OpenAddressingHashTable&) = delete;
    OpenAddressingHashTable& operator=(const OpenAddressingHashTable&) = delete;

    int h1(int key) const {
        int m = key % cap;
        return (m < 0) ? (m + cap) : m;
    }

    int h2(int key) const {
        int k = (key < 0) ? -key : key;
        return secondPrime - (k % secondPrime);
    }

    static int largestPrimeBelow(int n);

public:
    OpenAddressingHashTable(int tableSize, ProbingMode probingMode);
    ~OpenAddressingHashTable();

    bool insert(const Student& s, int* probesOut = nullptr);
    bool search(int id, Student& out, int* probesOut = nullptr) const;
    bool remove(int id);
    void clear();

    int size() const { return count; }
    int capacity() const { return cap; }
    int secondaryPrime() const { return secondPrime; }
    HashMetrics getMetrics() const { return metrics; }
};

class LookupEngine {
private:
    static bool binaryRecHelper(const Student* sortedArr, int low, int high,
                                int targetId, Student& out, int& comparisons);

public:
    static bool linearSearch(const Student* arr, int n, int targetId,
                             Student& out, int& comparisons);
    static bool binarySearchIterative(const Student* sortedArr, int n, int targetId,
                                      Student& out, int& comparisons);
    static bool binarySearchRecursive(const Student* sortedArr, int n, int targetId,
                                      Student& out, int& comparisons);
};

#endif
