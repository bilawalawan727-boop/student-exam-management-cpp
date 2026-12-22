#pragma once
#include "student.h"
#include <vector>

struct SLLNode {
    Student data;
    SLLNode* next = nullptr;
    explicit SLLNode(const Student& s) : data(s) {}
};

class SinglyLinkedList {
public:
    SLLNode* head = nullptr;
    ~SinglyLinkedList();

    bool insert(const Student& s);
    const Student* search(long long rollNo) const;
    bool updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]);
    bool remove(long long rollNo);
    void collectAll(std::vector<Student>& out) const;
    void clear();
};