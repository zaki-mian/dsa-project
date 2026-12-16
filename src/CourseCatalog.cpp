#include "../include/CourseCatalog.h"
#include "../include/Queue.h"
#include <iostream>
#include <iomanip>

// CourseBST implementation

CourseBST::CourseBST() : root(nullptr), nodeCount(0) {}

CourseBST::~CourseBST() {
    clear();
}

void CourseBST::destroyRec(BSTNode* node) {
    if (!node) return;
    destroyRec(node->left);
    destroyRec(node->right);
    delete node;
}

void CourseBST::clear() {
    destroyRec(root);
    root = nullptr;
    nodeCount = 0;
}

bool CourseBST::insert(const Course& c) {
    if (c.code.empty()) return false;
    if (!root) {
        root = new BSTNode(c);
        ++nodeCount;
        return true;
    }

    BSTNode* curr = root;
    BSTNode* parent = nullptr;
    while (curr) {
        parent = curr;
        if (c.code == curr->data.code) {
            return false; // Duplicate course code rejected
        } else if (c.code < curr->data.code) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (c.code < parent->data.code) {
        parent->left = new BSTNode(c);
    } else {
        parent->right = new BSTNode(c);
    }
    ++nodeCount;
    return true;
}

bool CourseBST::search(const std::string& code, Course& out, int* comparisonsOut) const {
    int comps = 0;
    BSTNode* curr = root;
    while (curr) {
        ++comps;
        if (code == curr->data.code) {
            out = curr->data;
            if (comparisonsOut) *comparisonsOut = comps;
            return true;
        }
        if (code < curr->data.code) curr = curr->left;
        else curr = curr->right;
    }
    if (comparisonsOut) *comparisonsOut = comps;
    return false;
}

CourseBST::BSTNode* CourseBST::findMin(BSTNode* node) const {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

CourseBST::BSTNode* CourseBST::removeRec(BSTNode* node, const std::string& code, bool& removed) {
    if (!node) return nullptr;

    if (code < node->data.code) {
        node->left = removeRec(node->left, code, removed);
    } else if (code > node->data.code) {
        node->right = removeRec(node->right, code, removed);
    } else {
        removed = true;
        // Case 1 & 2: zero or one child
        if (!node->left) {
            BSTNode* rightChild = node->right;
            delete node;
            return rightChild;
        }
        if (!node->right) {
            BSTNode* leftChild = node->left;
            delete node;
            return leftChild;
        }
        // Case 3: two children -> replace with inorder successor
        BSTNode* succ = findMin(node->right);
        node->data = succ->data;
        bool dummy = false;
        node->right = removeRec(node->right, succ->data.code, dummy);
    }
    return node;
}

bool CourseBST::remove(const std::string& code) {
    bool removed = false;
    root = removeRec(root, code, removed);
    if (removed) --nodeCount;
    return removed;
}

int CourseBST::heightRec(BSTNode* node) const {
    if (!node) return 0;
    int lh = heightRec(node->left);
    int rh = heightRec(node->right);
    return 1 + (lh > rh ? lh : rh);
}

int CourseBST::height() const {
    return heightRec(root);
}

void CourseBST::inorderRec(BSTNode* node) const {
    if (!node) return;
    inorderRec(node->left);
    std::cout << "  " << std::left << std::setw(9) << node->data.code
              << std::setw(34) << node->data.title
              << std::setw(5) << node->data.creditHours
              << std::setw(14) << node->data.department
              << node->data.program << "\n";
    inorderRec(node->right);
}

void CourseBST::printInorder() const {
    if (!root) {
        std::cout << "  Catalog is empty.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(9) << "Code"
              << std::setw(34) << "Course Title"
              << std::setw(5) << "Cr."
              << std::setw(14) << "Dept"
              << "Program\n";
    inorderRec(root);
}

void CourseBST::preorderRec(BSTNode* node, int& printed) const {
    if (!node) return;
    if (printed > 0) std::cout << " -> ";
    if (printed > 0 && printed % 7 == 0) std::cout << "\n  ";
    std::cout << node->data.code;
    ++printed;
    preorderRec(node->left, printed);
    preorderRec(node->right, printed);
}

void CourseBST::printPreorder() const {
    if (!root) {
        std::cout << "  [empty]\n";
        return;
    }
    int printed = 0;
    std::cout << "  ";
    preorderRec(root, printed);
    std::cout << "\n";
}

void CourseBST::postorderRec(BSTNode* node, int& printed) const {
    if (!node) return;
    postorderRec(node->left, printed);
    postorderRec(node->right, printed);
    if (printed > 0) std::cout << " -> ";
    if (printed > 0 && printed % 7 == 0) std::cout << "\n  ";
    std::cout << node->data.code;
    ++printed;
}

void CourseBST::printPostorder() const {
    if (!root) {
        std::cout << "  [empty]\n";
        return;
    }
    int printed = 0;
    std::cout << "  ";
    postorderRec(root, printed);
    std::cout << "\n";
}

void CourseBST::printLevelOrder() const {
    if (!root) {
        std::cout << "  [empty]\n";
        return;
    }
    Queue<BSTNode*> q;
    q.enqueue(root);
    int level = 0;
    while (!q.isEmpty()) {
        int levelWidth = q.size();
        std::cout << "  L" << level << ": ";
        for (int i = 0; i < levelWidth; ++i) {
            BSTNode* curr = nullptr;
            q.dequeue(curr);
            if (i > 0) std::cout << "  ";
            std::cout << curr->data.code;
            if (curr->left) q.enqueue(curr->left);
            if (curr->right) q.enqueue(curr->right);
        }
        std::cout << "\n";
        ++level;
    }
}

void CourseBST::collectInorderCodesRec(BSTNode* node, std::string& acc) const {
    if (!node) return;
    collectInorderCodesRec(node->left, acc);
    if (!acc.empty()) acc += ",";
    acc += node->data.code;
    collectInorderCodesRec(node->right, acc);
}

std::string CourseBST::inorderCodeSequence() const {
    std::string res;
    collectInorderCodesRec(root, res);
    return res;
}

// AcademicHierarchy implementation

AcademicHierarchy::AcademicHierarchy(const std::string& universityTitle) {
    root = new HNode("", universityTitle);
}

AcademicHierarchy::~AcademicHierarchy() {
    destroyRec(root);
}

void AcademicHierarchy::destroyRec(HNode* node) {
    if (!node) return;
    HNode* child = node->firstChild;
    while (child) {
        HNode* next = child->nextSibling;
        destroyRec(child);
        child = next;
    }
    delete node;
}

AcademicHierarchy::HNode* AcademicHierarchy::findOrCreateChild(
    HNode* parent, const std::string& tag, const std::string& label) {
    HNode* curr = parent->firstChild;
    HNode* last = nullptr;
    while (curr) {
        if ((!tag.empty() && curr->codeTag == tag) || (tag.empty() && curr->label == label)) {
            return curr;
        }
        last = curr;
        curr = curr->nextSibling;
    }
    HNode* fresh = new HNode(tag, label);
    if (!last) parent->firstChild = fresh;
    else last->nextSibling = fresh;
    return fresh;
}

void AcademicHierarchy::registerCourse(const Course& c) {
    HNode* deptNode = findOrCreateChild(root, "", "Dept. of " + c.department);
    HNode* progNode = findOrCreateChild(deptNode, "", c.program);
    std::string leafLabel = c.code + " - " + c.title + " (" + std::to_string(c.creditHours) + " cr)";
    findOrCreateChild(progNode, c.code, leafLabel);
}

bool AcademicHierarchy::removeLeafByTagRec(HNode* parent, const std::string& codeTag) {
    if (!parent) return false;
    HNode* curr = parent->firstChild;
    HNode* prev = nullptr;
    while (curr) {
        if (curr->codeTag == codeTag && curr->firstChild == nullptr) {
            if (prev) prev->nextSibling = curr->nextSibling;
            else parent->firstChild = curr->nextSibling;
            delete curr;
            return true;
        }
        if (removeLeafByTagRec(curr, codeTag)) {
            // Prune empty intermediate program/department branches
            if (curr->firstChild == nullptr && curr->codeTag.empty()) {
                if (prev) prev->nextSibling = curr->nextSibling;
                else parent->firstChild = curr->nextSibling;
                delete curr;
            }
            return true;
        }
        prev = curr;
        curr = curr->nextSibling;
    }
    return false;
}

bool AcademicHierarchy::unregisterCourse(const std::string& code) {
    return removeLeafByTagRec(root, code);
}

void AcademicHierarchy::printNodeRec(const HNode* node, const std::string& prefix,
                                     bool isLast, bool isRoot) const {
    (void)isLast;
    if (!node) return;

    if (isRoot) {
        std::cout << "  " << node->label << "\n";
    } else {
        std::cout << "  " << prefix << node->label << "\n";
    }

    std::string childPrefix = isRoot ? "  " : (prefix + "   ");
    const HNode* child = node->firstChild;
    while (child) {
        printNodeRec(child, childPrefix, false, false);
        child = child->nextSibling;
    }
}

void AcademicHierarchy::printHierarchy() const {
    printNodeRec(root, "", true, true);
}
