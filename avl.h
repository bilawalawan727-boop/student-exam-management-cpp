#pragma once
#include "student.h"
#include <vector>

struct AVLNode {
    Student data;
    AVLNode* left = nullptr;
    AVLNode* right = nullptr;
    int height = 1;
    explicit AVLNode(const Student& s) : data(s) {}
};

class AVLTree {
public:
    AVLNode* root = nullptr;
    ~AVLTree();

    bool insert(const Student& s);
    const Student* search(long long rollNo) const;
    bool updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]);
    bool remove(long long rollNo);
    void collectAll(std::vector<Student>& out) const;
    void clear();
};