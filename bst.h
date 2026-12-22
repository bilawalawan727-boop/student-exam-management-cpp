#pragma once
#include "student.h"
#include <vector>

struct BSTNode {
    Student data;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
    explicit BSTNode(const Student& s) : data(s) {}
};

class BSTree {
public:
    BSTNode* root = nullptr;
    ~BSTree();

    bool insert(const Student& s);
    const Student* search(long long rollNo) const;
    bool updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]);
    bool remove(long long rollNo);
    void collectAll(std::vector<Student>& out) const;
    void clear();
};