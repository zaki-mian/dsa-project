#ifndef MODELS_H
#define MODELS_H

#include <string>

template <typename T>
inline void swapItems(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

struct Student {
    int id;
    std::string name;
    double cgpa;

    Student() : id(0), name(""), cgpa(0.0) {}
    Student(int id_, const std::string& name_, double cgpa_)
        : id(id_), name(name_), cgpa(cgpa_) {}
};

enum SortField {
    SORT_BY_ID = 0,
    SORT_BY_NAME = 1,
    SORT_BY_CGPA = 2
};

enum SortAlgorithm {
    ALG_BUBBLE = 0,
    ALG_INSERTION = 1,
    ALG_SELECTION = 2,
    ALG_SHELL = 3,
    ALG_MERGE = 4,
    ALG_QUICK = 5,
    ALG_HEAP = 6
};

struct SortStats {
    long long comparisons;
    long long swaps;

    SortStats() : comparisons(0), swaps(0) {}
};

enum EditType {
    EDIT_INSERT = 0,
    EDIT_DELETE = 1,
    EDIT_UPDATE_CGPA = 2
};

struct EditAction {
    EditType type;
    Student before;
    Student after;

    EditAction() : type(EDIT_INSERT), before(), after() {}
    EditAction(EditType t, const Student& b, const Student& a)
        : type(t), before(b), after(a) {}
};

struct ServiceTicket {
    int ticketNo;
    int studentId;
    std::string studentName;
    std::string category;
    std::string note;

    ServiceTicket() : ticketNo(0), studentId(0), studentName(""), category(""), note("") {}
    ServiceTicket(int no, int sid, const std::string& sname,
                  const std::string& cat, const std::string& n)
        : ticketNo(no), studentId(sid), studentName(sname), category(cat), note(n) {}
};

struct Course {
    std::string code;
    std::string title;
    int creditHours;
    std::string department;
    std::string program;

    Course() : code(""), title(""), creditHours(0), department(""), program("") {}
    Course(const std::string& c, const std::string& t, int cr,
           const std::string& dept, const std::string& prog)
        : code(c), title(t), creditHours(cr), department(dept), program(prog) {}
};

#endif
