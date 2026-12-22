#include "bst.h"
#include <vector>

namespace {
BSTNode* minNode(BSTNode* n) {
    while (n && n->left) n = n->left;
    return n;
}

BSTNode* removeNode(BSTNode* n, long long rollNo, bool& removed) {
    if (!n) return nullptr;
    if (rollNo < n->data.rollNo) n->left = removeNode(n->left, rollNo, removed);
    else if (rollNo > n->data.rollNo) n->right = removeNode(n->right, rollNo, removed);
    else {
        removed = true;
        if (!n->left) {
            BSTNode* r = n->right;
            delete n;
            return r;
        }
        if (!n->right) {
            BSTNode* l = n->left;
            delete n;
            return l;
        }
        BSTNode* succ = minNode(n->right);
        n->data = succ->data;
        n->right = removeNode(n->right, succ->data.rollNo, removed);
    }
    return n;
}

void inorderCollect(BSTNode* n, std::vector<Student>& out) {
    if (!n) return;
    inorderCollect(n->left, out);
    out.push_back(n->data);
    inorderCollect(n->right, out);
}
} // namespace

BSTree::~BSTree() { clear(); }

void BSTree::clear() {
    if (!root) return;
    std::vector<BSTNode*> stack;
    stack.push_back(root);
    while (!stack.empty()) {
        BSTNode* cur = stack.back();
        stack.pop_back();
        if (cur->left) stack.push_back(cur->left);
        if (cur->right) stack.push_back(cur->right);
        delete cur;
    }
    root = nullptr;
}

bool BSTree::insert(const Student& s) {
    if (!root) {
        root = new BSTNode(s);
        return true;
    }
    BSTNode* cur = root;
    while (cur) {
        if (s.rollNo < cur->data.rollNo) {
            if (!cur->left) {
                cur->left = new BSTNode(s);
                return true;
            }
            cur = cur->left;
        } else if (s.rollNo > cur->data.rollNo) {
            if (!cur->right) {
                cur->right = new BSTNode(s);
                return true;
            }
            cur = cur->right;
        } else {
            return false;
        }
    }
    return false;
}

const Student* BSTree::search(long long rollNo) const {
    BSTNode* cur = root;
    while (cur) {
        if (rollNo == cur->data.rollNo) return &cur->data;
        cur = (rollNo < cur->data.rollNo) ? cur->left : cur->right;
    }
    return nullptr;
}

bool BSTree::updateMarks(long long rollNo, const int newMarks[SUBJECT_COUNT]) {
    BSTNode* cur = root;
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

bool BSTree::remove(long long rollNo) {
    bool ok = false;
    root = removeNode(root, rollNo, ok);
    return ok;
}

void BSTree::collectAll(std::vector<Student>& out) const {
    out.clear();
    inorderCollect(root, out);
}