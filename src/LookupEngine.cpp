#include "../include/LookupEngine.h"

// ChainingHashTable implementation

ChainingHashTable::ChainingHashTable(int tableSize)
    : buckets(nullptr), cap(tableSize < 5 ? 5 : tableSize), count(0), metrics() {
    buckets = new Node*[cap];
    for (int i = 0; i < cap; ++i) {
        buckets[i] = nullptr;
    }
    metrics.tableSize = cap;
}

ChainingHashTable::~ChainingHashTable() {
    clear();
    delete[] buckets;
}

bool ChainingHashTable::insert(const Student& s, int* probesOut) {
    int idx = hash(s.id);
    int probes = 1; // Inspecting bucket head counts as 1 probe

    if (buckets[idx] != nullptr) {
        Node* curr = buckets[idx];
        while (curr) {
            if (curr->data.id == s.id) {
                curr->data = s; // Update existing payload if ID matches
                if (probesOut) *probesOut = probes;
                return false;
            }
            if (curr->next) ++probes;
            curr = curr->next;
        }
        // Bucket was non-empty -> collision on primary slot
        ++metrics.collisions;
        ++probes; // Linking after traversing chain
    }

    // Append at tail of bucket chain so probe count reflects full chain traversal
    Node* fresh = new Node(s, nullptr);
    if (!buckets[idx]) {
        buckets[idx] = fresh;
    } else {
        Node* tail = buckets[idx];
        while (tail->next) tail = tail->next;
        tail->next = fresh;
    }

    ++count;
    metrics.itemCount = count;
    metrics.totalInsertProbes += probes;
    if (probes > metrics.maxProbeLength) metrics.maxProbeLength = probes;
    if (probesOut) *probesOut = probes;
    return true;
}

bool ChainingHashTable::search(int id, Student& out, int* probesOut) const {
    int idx = hash(id);
    int probes = 0;
    Node* curr = buckets[idx];
    if (!curr) {
        if (probesOut) *probesOut = 1; // Checked empty bucket head
        return false;
    }
    while (curr) {
        ++probes;
        if (curr->data.id == id) {
            out = curr->data;
            if (probesOut) *probesOut = probes;
            return true;
        }
        curr = curr->next;
    }
    if (probesOut) *probesOut = probes;
    return false;
}

bool ChainingHashTable::remove(int id) {
    int idx = hash(id);
    Node* curr = buckets[idx];
    Node* prev = nullptr;
    while (curr) {
        if (curr->data.id == id) {
            if (prev) prev->next = curr->next;
            else buckets[idx] = curr->next;
            delete curr;
            --count;
            metrics.itemCount = count;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void ChainingHashTable::clear() {
    for (int i = 0; i < cap; ++i) {
        Node* curr = buckets[i];
        while (curr) {
            Node* victim = curr;
            curr = curr->next;
            delete victim;
        }
        buckets[i] = nullptr;
    }
    count = 0;
    metrics = HashMetrics();
    metrics.tableSize = cap;
}

// OpenAddressingHashTable implementation

int OpenAddressingHashTable::largestPrimeBelow(int n) {
    for (int cand = n - 1; cand >= 2; --cand) {
        bool prime = true;
        for (int d = 2; d * d <= cand; ++d) {
            if (cand % d == 0) {
                prime = false;
                break;
            }
        }
        if (prime) return cand;
    }
    return 2;
}

OpenAddressingHashTable::OpenAddressingHashTable(int tableSize, ProbingMode probingMode)
    : table(nullptr),
      cap(tableSize < 5 ? 5 : tableSize),
      secondPrime(largestPrimeBelow(tableSize < 5 ? 5 : tableSize)),
      count(0),
      mode(probingMode),
      metrics() {
    table = new Slot[cap];
    metrics.tableSize = cap;
}

OpenAddressingHashTable::~OpenAddressingHashTable() {
    delete[] table;
}

bool OpenAddressingHashTable::insert(const Student& s, int* probesOut) {
    if (count >= cap) {
        if (probesOut) *probesOut = cap;
        return false;
    }

    int base = h1(s.id);
    int step = (mode == PROBE_DOUBLE_HASH) ? h2(s.id) : 1;
    int firstDeleted = -1;
    int probes = 0;

    for (int i = 0; i < cap; ++i) {
        int idx = (base + i * step) % cap;
        ++probes;

        if (table[idx].state == SLOT_OCCUPIED) {
            if (table[idx].data.id == s.id) {
                table[idx].data = s;
                if (probesOut) *probesOut = probes;
                return false;
            }
        } else if (table[idx].state == SLOT_DELETED) {
            if (firstDeleted == -1) firstDeleted = idx;
        } else { // SLOT_EMPTY
            int target = (firstDeleted != -1) ? firstDeleted : idx;
            table[target].data = s;
            table[target].state = SLOT_OCCUPIED;
            ++count;
            metrics.itemCount = count;
            if (probes > 1) ++metrics.collisions;
            metrics.totalInsertProbes += probes;
            if (probes > metrics.maxProbeLength) metrics.maxProbeLength = probes;
            if (probesOut) *probesOut = probes;
            return true;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted].data = s;
        table[firstDeleted].state = SLOT_OCCUPIED;
        ++count;
        metrics.itemCount = count;
        if (probes > 1) ++metrics.collisions;
        metrics.totalInsertProbes += probes;
        if (probes > metrics.maxProbeLength) metrics.maxProbeLength = probes;
        if (probesOut) *probesOut = probes;
        return true;
    }

    if (probesOut) *probesOut = probes;
    return false;
}

bool OpenAddressingHashTable::search(int id, Student& out, int* probesOut) const {
    int base = h1(id);
    int step = (mode == PROBE_DOUBLE_HASH) ? h2(id) : 1;
    int probes = 0;

    for (int i = 0; i < cap; ++i) {
        int idx = (base + i * step) % cap;
        ++probes;

        if (table[idx].state == SLOT_EMPTY) {
            if (probesOut) *probesOut = probes;
            return false;
        }
        if (table[idx].state == SLOT_OCCUPIED && table[idx].data.id == id) {
            out = table[idx].data;
            if (probesOut) *probesOut = probes;
            return true;
        }
    }
    if (probesOut) *probesOut = probes;
    return false;
}

bool OpenAddressingHashTable::remove(int id) {
    int base = h1(id);
    int step = (mode == PROBE_DOUBLE_HASH) ? h2(id) : 1;

    for (int i = 0; i < cap; ++i) {
        int idx = (base + i * step) % cap;
        if (table[idx].state == SLOT_EMPTY) return false;
        if (table[idx].state == SLOT_OCCUPIED && table[idx].data.id == id) {
            table[idx].state = SLOT_DELETED;
            --count;
            metrics.itemCount = count;
            return true;
        }
    }
    return false;
}

void OpenAddressingHashTable::clear() {
    for (int i = 0; i < cap; ++i) {
        table[i].state = SLOT_EMPTY;
    }
    count = 0;
    metrics = HashMetrics();
    metrics.tableSize = cap;
}

// LookupEngine implementation

bool LookupEngine::linearSearch(const Student* arr, int n, int targetId,
                                Student& out, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; ++i) {
        ++comparisons;
        if (arr[i].id == targetId) {
            out = arr[i];
            return true;
        }
    }
    return false;
}

bool LookupEngine::binarySearchIterative(const Student* sortedArr, int n, int targetId,
                                         Student& out, int& comparisons) {
    comparisons = 0;
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++comparisons;
        if (sortedArr[mid].id == targetId) {
            out = sortedArr[mid];
            return true;
        }
        if (targetId < sortedArr[mid].id) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return false;
}

bool LookupEngine::binaryRecHelper(const Student* sortedArr, int low, int high,
                                   int targetId, Student& out, int& comparisons) {
    if (low > high) return false;
    int mid = low + (high - low) / 2;
    ++comparisons;
    if (sortedArr[mid].id == targetId) {
        out = sortedArr[mid];
        return true;
    }
    if (targetId < sortedArr[mid].id) {
        return binaryRecHelper(sortedArr, low, mid - 1, targetId, out, comparisons);
    }
    return binaryRecHelper(sortedArr, mid + 1, high, targetId, out, comparisons);
}

bool LookupEngine::binarySearchRecursive(const Student* sortedArr, int n, int targetId,
                                         Student& out, int& comparisons) {
    comparisons = 0;
    if (n <= 0) return false;
    return binaryRecHelper(sortedArr, 0, n - 1, targetId, out, comparisons);
}
