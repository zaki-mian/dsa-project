#include "../include/StudentList.h"
#include <iostream>
#include <iomanip>

namespace {

char toLowerAscii(char c) {
    if (c >= 'A' && c <= 'Z') return static_cast<char>(c - 'A' + 'a');
    return c;
}

bool containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) return true;
    if (needle.size() > haystack.size()) return false;
    for (size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
        bool ok = true;
        for (size_t j = 0; j < needle.size(); ++j) {
            if (toLowerAscii(haystack[i + j]) != toLowerAscii(needle[j])) {
                ok = false;
                break;
            }
        }
        if (ok) return true;
    }
    return false;
}

struct StudentComparator {
    SortField field;
    explicit StudentComparator(SortField f) : field(f) {}

    bool operator()(const Student& a, const Student& b) const {
        if (field == SORT_BY_ID) {
            return a.id < b.id;
        }
        if (field == SORT_BY_NAME) {
            if (a.name != b.name) return a.name < b.name;
            return a.id < b.id;
        }
        // CGPA sorted descending (merit order); ties broken by ascending ID
        if (a.cgpa != b.cgpa) return a.cgpa > b.cgpa;
        return a.id < b.id;
    }
};

} // namespace

StudentList::StudentList() : head(nullptr), tail(nullptr), count(0) {}

StudentList::~StudentList() {
    clear();
}

StudentList::DNode* StudentList::findNode(int id, int* comparisonsOut) const {
    int comps = 0;
    DNode* curr = head;
    while (curr) {
        ++comps;
        if (curr->data.id == id) {
            if (comparisonsOut) *comparisonsOut = comps;
            return curr;
        }
        curr = curr->next;
    }
    if (comparisonsOut) *comparisonsOut = comps;
    return nullptr;
}

bool StudentList::insert(const Student& s) {
    if (s.id <= 0 || s.cgpa < 0.0 || s.cgpa > 4.0) return false;
    if (findNode(s.id) != nullptr) return false;

    DNode* node = new DNode(s);
    if (!tail) {
        head = tail = node;
    } else {
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    ++count;
    return true;
}

bool StudentList::removeById(int id, Student* removedOut) {
    DNode* target = findNode(id);
    if (!target) return false;

    if (removedOut) *removedOut = target->data;

    if (target->prev) target->prev->next = target->next;
    else head = target->next;

    if (target->next) target->next->prev = target->prev;
    else tail = target->prev;

    delete target;
    --count;
    return true;
}

bool StudentList::updateCgpa(int id, double newCgpa, Student* beforeOut) {
    if (newCgpa < 0.0 || newCgpa > 4.0) return false;
    DNode* target = findNode(id);
    if (!target) return false;

    if (beforeOut) *beforeOut = target->data;
    target->data.cgpa = newCgpa;
    return true;
}

bool StudentList::findById(int id, Student& out, int* comparisonsOut) const {
    DNode* target = findNode(id, comparisonsOut);
    if (!target) return false;
    out = target->data;
    return true;
}

int StudentList::searchByName(const std::string& query, bool printMatches) const {
    int matches = 0;
    DNode* curr = head;
    while (curr) {
        if (containsIgnoreCase(curr->data.name, query)) {
            if (printMatches) {
                if (matches == 0) {
                    std::cout << "  " << std::left << std::setw(10) << "ID"
                              << std::setw(26) << "Student Name"
                              << std::right << std::setw(6) << "CGPA" << "\n";
                }
                std::cout << "  " << std::left << std::setw(10) << curr->data.id
                          << std::setw(26) << curr->data.name
                          << std::right << std::setw(6) << std::fixed << std::setprecision(2)
                          << curr->data.cgpa << "\n";
            }
            ++matches;
        }
        curr = curr->next;
    }
    return matches;
}

void StudentList::exportArray(Student*& outArr, int& outLen) const {
    outLen = count;
    if (count == 0) {
        outArr = nullptr;
        return;
    }
    outArr = new Student[count];
    DNode* curr = head;
    int idx = 0;
    while (curr) {
        outArr[idx++] = curr->data;
        curr = curr->next;
    }
}

void StudentList::replaceFromArray(const Student* arr, int n) {
    // If sizes match, overwrite payloads in-place to avoid heap churn
    if (n == count) {
        DNode* curr = head;
        for (int i = 0; i < n && curr; ++i) {
            curr->data = arr[i];
            curr = curr->next;
        }
        return;
    }
    clear();
    for (int i = 0; i < n; ++i) {
        insert(arr[i]);
    }
}

void StudentList::sort(SortField field, SortAlgorithm alg, SortStats* statsOut) {
    SortStats localStats;
    if (count <= 1) {
        if (statsOut) *statsOut = localStats;
        return;
    }
    Student* buf = nullptr;
    int n = 0;
    exportArray(buf, n);

    StudentComparator cmp(field);
    Sorter<Student, StudentComparator>::run(buf, n, alg, cmp, localStats);
    replaceFromArray(buf, n);

    delete[] buf;
    if (statsOut) *statsOut = localStats;
}

void StudentList::display(int maxRows) const {
    if (!head) {
        std::cout << "  No student records found.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(5) << "No."
              << std::setw(10) << "ID"
              << std::setw(26) << "Student Name"
              << std::right << std::setw(6) << "CGPA" << "\n";

    DNode* curr = head;
    int shown = 0;
    while (curr) {
        if (maxRows > 0 && shown >= maxRows) {
            std::cout << "  (" << (count - shown) << " more records, " << count << " total)\n";
            break;
        }
        std::cout << "  " << std::left << std::setw(5) << (shown + 1)
                  << std::setw(10) << curr->data.id
                  << std::setw(26) << curr->data.name
                  << std::right << std::setw(6) << std::fixed << std::setprecision(2)
                  << curr->data.cgpa << "\n";
        curr = curr->next;
        ++shown;
    }
}

void StudentList::clear() {
    while (head) {
        DNode* victim = head;
        head = head->next;
        delete victim;
    }
    tail = nullptr;
    count = 0;
}

const char* StudentList::algorithmName(SortAlgorithm alg) {
    switch (alg) {
        case ALG_BUBBLE:    return "Bubble Sort";
        case ALG_INSERTION: return "Insertion Sort";
        case ALG_SELECTION: return "Selection Sort";
        case ALG_SHELL:     return "Shell Sort (Knuth)";
        case ALG_MERGE:     return "Merge Sort";
        case ALG_QUICK:     return "Quick Sort (Lomuto)";
        case ALG_HEAP:      return "Heap Sort";
    }
    return "Unknown";
}

const char* StudentList::fieldName(SortField field) {
    switch (field) {
        case SORT_BY_ID:   return "Student ID (asc)";
        case SORT_BY_NAME: return "Name (A-Z)";
        case SORT_BY_CGPA: return "CGPA (desc)";
    }
    return "Unknown";
}
