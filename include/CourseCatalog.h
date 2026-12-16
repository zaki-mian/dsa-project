#ifndef COURSE_CATALOG_H
#define COURSE_CATALOG_H

#include "Models.h"
#include <string>

/*
 * Module M4: CourseBST (Binary Search Tree keyed by course code) &
 *            AcademicHierarchy (Left-child / right-sibling N-ary tree for Dept -> Program -> Course)
 *
 * CourseBST Operations:
 *   insert(course)             - Inserts course by code.         Avg: O(log n), Worst: O(n)
 *   search(code, out, comps)   - Finds course by code.           Avg: O(log n), Worst: O(n)
 *   remove(code)               - Deletes node (0, 1, 2 children).Avg: O(log n), Worst: O(n)
 *   printInorder()             - L-Root-R sorted listing.        Time: O(n)
 *   printPreorder()            - Root-L-R listing.               Time: O(n)
 *   printPostorder()           - L-R-Root listing.               Time: O(n)
 *   printLevelOrder()          - Breadth-first via Queue<Node*>. Time: O(n)
 *   height() / size()          - Tree height / node count.       Time: O(n) / O(1)
 *
 * AcademicHierarchy Operations:
 *   addCoursePath(dept, prog, courseLabel) - Inserts 3-level hierarchy path. Time: O(d + p + c)
 *   removeCourseLeaf(courseCode)           - Removes course from hierarchy.  Time: O(N)
 *   printRecursive()                       - Indented recursive tree walk.   Time: O(N)
 */

class CourseBST {
private:
    struct BSTNode {
        Course data;
        BSTNode* left;
        BSTNode* right;
        explicit BSTNode(const Course& c) : data(c), left(nullptr), right(nullptr) {}
    };

    BSTNode* root;
    int nodeCount;

    CourseBST(const CourseBST&) = delete;
    CourseBST& operator=(const CourseBST&) = delete;

    BSTNode* removeRec(BSTNode* node, const std::string& code, bool& removed);
    BSTNode* findMin(BSTNode* node) const;
    void destroyRec(BSTNode* node);
    int heightRec(BSTNode* node) const;

    void inorderRec(BSTNode* node) const;
    void preorderRec(BSTNode* node, int& printed) const;
    void postorderRec(BSTNode* node, int& printed) const;
    void collectInorderCodesRec(BSTNode* node, std::string& acc) const;

public:
    CourseBST();
    ~CourseBST();

    bool insert(const Course& c);
    bool search(const std::string& code, Course& out, int* comparisonsOut = nullptr) const;
    bool remove(const std::string& code);

    void printInorder() const;
    void printPreorder() const;
    void printPostorder() const;
    void printLevelOrder() const;

    std::string inorderCodeSequence() const;
    int size() const { return nodeCount; }
    bool isEmpty() const { return root == nullptr; }
    int height() const;
    void clear();
};

class AcademicHierarchy {
private:
    struct HNode {
        std::string codeTag; // Used to match leaves on removal (empty for dept/program)
        std::string label;
        HNode* firstChild;
        HNode* nextSibling;

        HNode(const std::string& tag, const std::string& lbl)
            : codeTag(tag), label(lbl), firstChild(nullptr), nextSibling(nullptr) {}
    };

    HNode* root;

    AcademicHierarchy(const AcademicHierarchy&) = delete;
    AcademicHierarchy& operator=(const AcademicHierarchy&) = delete;

    void destroyRec(HNode* node);
    HNode* findOrCreateChild(HNode* parent, const std::string& tag, const std::string& label);
    bool removeLeafByTagRec(HNode* parent, const std::string& codeTag);
    void printNodeRec(const HNode* node, const std::string& prefix, bool isLast, bool isRoot) const;

public:
    explicit AcademicHierarchy(const std::string& universityTitle = "University Academic Catalog");
    ~AcademicHierarchy();

    void registerCourse(const Course& c);
    bool unregisterCourse(const std::string& code);
    void printHierarchy() const;
};

#endif
