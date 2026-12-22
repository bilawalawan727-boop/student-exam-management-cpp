#include "avl.h"
#include <algorithm>

namespace {
int h(AVLNode* n) { return n ? n->height : 0; }
int bf(AVLNode* n) { return n ? h(n->left) - h(n->right) : 0; }
void upd(AVLNode* n) {
    if (n) n->height = 1 + std::max(h(n->left), h(n->right));
}

AVLNode* rotRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* t2 = x->right;
    x->right = y;
    y->left = t2;
    upd(y); upd(x);
    return x;
}

AVLNode* rotLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* t2 = y->left;
    y->left = x;
    x->right = t2;
    upd(x); upd(y);
    return y;
}

AVLNode* rebalance(AVLNode* n) {
    upd(n);
    int balance = bf(n);
    if (balance > 1) {
        if (bf(n->left) < 0) n->left = rotLeft(n->left);
        return rotRight(n);
    }
    if (balance < -1) {
        if (bf(n->right) > 0) n->right = rotRight(n->right);
        return rotLeft(n);
    }
    return n;
}

AVLNode* insertNode(AVLNode* n, const Student& s, bool& inserted) {
    if (!n) { inserted = true; return new AVLNode(s); }
    if (s.rollNo < n->data.rollNo) n->left = insertNode(n->left, s, inserted);
    else if (s.rollNo > n->data.rollNo) n->right = insertNode(n->right, s, inserted);
    else { inserted = false; return n; }
    return rebalance(n);
}

AVLNode* minNode(AVLNode* n) {
    while (n && n->left) n = n->left;
    return n;
}

AVLNode* removeNode(AVLNode* n, long long rollNo, bool& removed) {
    if (!n) return nullptr;
    if (rollNo < n->data.rollNo) n->left = removeNode(n->left, rollNo, removed);
    else if (rollNo > n->data.rollNo) n->right = removeNode(n->right, rollNo, removed);
    else {
        removed = true;
        if (!n->left || !n->right) {
            AVLNode* temp = n->left ? n->left : n->right;
            delete n;
            return temp;
        }
        AVLNode* succ = minNode(n->right);
        n->data = succ->data;
        n->right = removeNode(n->right, succ->data.rollNo, removed);
    }
    return rebalance(n);
}

void inorderCollect(AVLNode* n, std::vector<Student>& out) {
    if (!n) return;
    inorderCollect(n->left, out);
    out.push_back(n->data);
    inorderCollect(n->right, out);
}

void freeTree(AVLNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}
} // namespace

AVLTree::~AVLTree() { clear(); }
void AVLTree::clear() { freeTree(root); root = nullptr; }

bool AVLTree::insert(const Student& s) {
    bool ok = false;
    root = insertNode(root, s, ok);
    return ok;
}

const Student* AVLTree::search(long long rollNo) const {
    AVLNode* cur = root;
    while (cur) {
        if (rollNo == cur->data.rollNo) return &cur->data;
        cur = (rollNo < cur->data.rollNo) ? cur->left : cur->right;
    }
    return nullptr;
}

bool AVLTree::updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]) {
    AVLNode* cur = root;
    while (cur) {
        if (rollNo == cur->data.rollNo) {
            for (int i = 0; i < SUBJECT_COUNT; ++i) cur->data.marks[i] = newMarks[i];
            calculateResults(cur->data);
            return true;
        }
        cur = (rollNo < cur->data.rollNo) ? cur->left : cur->right;
    }
    return false;
}

bool AVLTree::remove(long long rollNo) {
    bool ok = false;
    root = removeNode(root, rollNo, ok);
    return ok;
}

void AVLTree::collectAll(std::vector<Student>& out) const {
    out.clear();
    inorderCollect(root, out);
}