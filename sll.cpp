#include "sll.h"

SinglyLinkedList::~SinglyLinkedList() { clear(); }

void SinglyLinkedList::clear() {
    while (head) {
        SLLNode* temp = head;
        head = head->next;
        delete temp;
    }
}

bool SinglyLinkedList::insert(const Student& s) {
    if (search(s.rollNo) != nullptr) return false;
    SLLNode* node = new SLLNode(s);
    node->next = head;
    head = node;
    return true;
}

const Student* SinglyLinkedList::search(long long rollNo) const {
    SLLNode* cur = head;
    while (cur) {
        if (cur->data.rollNo == rollNo) return &cur->data;
        cur = cur->next;
    }
    return nullptr;
}

bool SinglyLinkedList::updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]) {
    SLLNode* cur = head;
    while (cur) {
        if (cur->data.rollNo == rollNo) {
            for (int i = 0; i < SUBJECT_COUNT; ++i) cur->data.marks[i] = newMarks[i];
            calculateResults(cur->data);
            return true;
        }
        cur = cur->next;
    }
    return false;
}

bool SinglyLinkedList::remove(long long rollNo) {
    SLLNode* cur = head;
    SLLNode* prev = nullptr;
    while (cur) {
        if (cur->data.rollNo == rollNo) {
            if (prev) prev->next = cur->next;
            else head = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void SinglyLinkedList::collectAll(std::vector<Student>& out) const {
    out.clear();
    SLLNode* cur = head;
    while (cur) {
        out.push_back(cur->data);
        cur = cur->next;
    }
}