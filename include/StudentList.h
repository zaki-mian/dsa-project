#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include "Models.h"
#include <string>

/*
 * ADT: StudentList (Doubly-linked list of Student records + 7 sorting algorithms)
 *
 * Operations:
 *   insert(s)                 - Appends student if ID is unique.          Returns: bool.  Time: O(n) check, O(1) link
 *   removeById(id, out)       - Unlinks student with matching ID.         Returns: bool.  Time: O(n) search, O(1) unlink
 *   updateCgpa(id, cgpa, prev)- Updates CGPA of student with ID.          Returns: bool.  Time: O(n)
 *   findById(id, out, comps)  - Sequential scan by student ID.            Returns: bool.  Time: O(n)
 *   searchByName(substr)      - Prints records matching name substring.   Returns: int.   Time: O(n * m)
 *   sort(field, alg, stats)   - Sorts list using chosen algorithm/key.    Returns: void.  Time: O(n^2) or O(n log n)
 *   exportArray(arr, len)     - Copies records into raw new Student[n].   Returns: void.  Time: O(n)
 *   display(maxRows)          - Prints formatted table of records.        Returns: void.  Time: O(n)
 *   size() / isEmpty()        - Record count / emptiness check.           Returns: int/bool. Time: O(1)
 *   clear()                   - Frees all doubly-linked nodes.            Returns: void.  Time: O(n)
 */

class StudentList {
private:
    struct DNode {
        Student data;
        DNode* prev;
        DNode* next;
        explicit DNode(const Student& s) : data(s), prev(nullptr), next(nullptr) {}
    };

    DNode* head;
    DNode* tail;
    int count;

    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;

    DNode* findNode(int id, int* comparisonsOut = nullptr) const;

public:
    StudentList();
    ~StudentList();

    bool insert(const Student& s);
    bool removeById(int id, Student* removedOut = nullptr);
    bool updateCgpa(int id, double newCgpa, Student* beforeOut = nullptr);
    bool findById(int id, Student& out, int* comparisonsOut = nullptr) const;
    int searchByName(const std::string& query, bool printMatches = true) const;

    void sort(SortField field, SortAlgorithm alg, SortStats* statsOut = nullptr);
    void exportArray(Student*& outArr, int& outLen) const;
    void replaceFromArray(const Student* arr, int n);

    void display(int maxRows = 0) const;
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
    void clear();

    static const char* algorithmName(SortAlgorithm alg);
    static const char* fieldName(SortField field);
};

// Generic sorting suite implemented without any STL containers or <algorithm>.
// Used both for sorting Student arrays in M1 and running the 4x3 benchmark matrix in Section 8.
template <typename T, typename Less>
class Sorter {
private:
    static void bubbleSort(T* a, int n, Less cmp, SortStats& st) {
        for (int i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (int j = 0; j < n - 1 - i; ++j) {
                ++st.comparisons;
                if (cmp(a[j + 1], a[j])) {
                    swapItems(a[j], a[j + 1]);
                    ++st.swaps;
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    static void insertionSort(T* a, int n, Less cmp, SortStats& st) {
        for (int i = 1; i < n; ++i) {
            T key = a[i];
            int j = i - 1;
            bool moved = false;
            while (j >= 0) {
                ++st.comparisons;
                if (cmp(key, a[j])) {
                    a[j + 1] = a[j];
                    ++st.swaps;
                    moved = true;
                    --j;
                } else {
                    break;
                }
            }
            if (moved) {
                a[j + 1] = key;
            }
        }
    }

    static void selectionSort(T* a, int n, Less cmp, SortStats& st) {
        for (int i = 0; i < n - 1; ++i) {
            int minIdx = i;
            for (int j = i + 1; j < n; ++j) {
                ++st.comparisons;
                if (cmp(a[j], a[minIdx])) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                swapItems(a[i], a[minIdx]);
                ++st.swaps;
            }
        }
    }

    static void shellSort(T* a, int n, Less cmp, SortStats& st) {
        int gap = 1;
        while (gap < n / 3) {
            gap = 3 * gap + 1; // Knuth sequence: 1, 4, 13, 40, 121...
        }
        while (gap >= 1) {
            for (int i = gap; i < n; ++i) {
                T temp = a[i];
                int j = i;
                bool moved = false;
                while (j >= gap) {
                    ++st.comparisons;
                    if (cmp(temp, a[j - gap])) {
                        a[j] = a[j - gap];
                        ++st.swaps;
                        moved = true;
                        j -= gap;
                    } else {
                        break;
                    }
                }
                if (moved) {
                    a[j] = temp;
                }
            }
            gap /= 3;
        }
    }

    static void mergePass(T* a, T* aux, int left, int mid, int right, Less cmp, SortStats& st) {
        for (int k = left; k <= right; ++k) {
            aux[k] = a[k];
        }
        int i = left;
        int j = mid + 1;
        for (int k = left; k <= right; ++k) {
            if (i > mid) {
                a[k] = aux[j++];
                ++st.swaps;
            } else if (j > right) {
                a[k] = aux[i++];
                ++st.swaps;
            } else {
                ++st.comparisons;
                // Using !cmp(aux[j], aux[i]) preserves stability when keys are equal
                if (!cmp(aux[j], aux[i])) {
                    a[k] = aux[i++];
                } else {
                    a[k] = aux[j++];
                }
                ++st.swaps;
            }
        }
    }

    static void mergeRec(T* a, T* aux, int left, int right, Less cmp, SortStats& st) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        mergeRec(a, aux, left, mid, cmp, st);
        mergeRec(a, aux, mid + 1, right, cmp, st);
        mergePass(a, aux, left, mid, right, cmp, st);
    }

    static void mergeSort(T* a, int n, Less cmp, SortStats& st) {
        if (n <= 1) return;
        T* aux = new T[n];
        mergeRec(a, aux, 0, n - 1, cmp, st);
        delete[] aux;
    }

    static int partitionLomuto(T* a, int low, int high, Less cmp, SortStats& st) {
        T pivot = a[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            ++st.comparisons;
            if (cmp(a[j], pivot)) {
                ++i;
                if (i != j) {
                    swapItems(a[i], a[j]);
                    ++st.swaps;
                }
            }
        }
        if (i + 1 != high) {
            swapItems(a[i + 1], a[high]);
            ++st.swaps;
        }
        return i + 1;
    }

    // Tail-call loop keeps stack depth O(log n) even when sorted inputs trigger O(n^2) comparisons
    static void quickRec(T* a, int low, int high, Less cmp, SortStats& st) {
        while (low < high) {
            int p = partitionLomuto(a, low, high, cmp, st);
            if (p - low < high - p) {
                quickRec(a, low, p - 1, cmp, st);
                low = p + 1;
            } else {
                quickRec(a, p + 1, high, cmp, st);
                high = p - 1;
            }
        }
    }

    static void siftDownMax(T* a, int n, int idx, Less cmp, SortStats& st) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int largest = idx;

            if (left < n) {
                ++st.comparisons;
                if (cmp(a[largest], a[left])) {
                    largest = left;
                }
            }
            if (right < n) {
                ++st.comparisons;
                if (cmp(a[largest], a[right])) {
                    largest = right;
                }
            }
            if (largest != idx) {
                swapItems(a[idx], a[largest]);
                ++st.swaps;
                idx = largest;
            } else {
                break;
            }
        }
    }

    static void heapSort(T* a, int n, Less cmp, SortStats& st) {
        for (int i = n / 2 - 1; i >= 0; --i) {
            siftDownMax(a, n, i, cmp, st);
        }
        for (int end = n - 1; end > 0; --end) {
            swapItems(a[0], a[end]);
            ++st.swaps;
            siftDownMax(a, end, 0, cmp, st);
        }
    }

public:
    static void run(T* a, int n, SortAlgorithm alg, Less cmp, SortStats& st) {
        st.comparisons = 0;
        st.swaps = 0;
        if (n <= 1) return;

        switch (alg) {
            case ALG_BUBBLE:    bubbleSort(a, n, cmp, st);    break;
            case ALG_INSERTION: insertionSort(a, n, cmp, st); break;
            case ALG_SELECTION: selectionSort(a, n, cmp, st); break;
            case ALG_SHELL:     shellSort(a, n, cmp, st);     break;
            case ALG_MERGE:     mergeSort(a, n, cmp, st);     break;
            case ALG_QUICK:     quickRec(a, 0, n - 1, cmp, st); break;
            case ALG_HEAP:      heapSort(a, n, cmp, st);      break;
        }
    }
};

#endif
