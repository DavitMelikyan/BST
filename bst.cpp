#include <iostream>


struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v, Node* l = nullptr, Node* r = nullptr) : val(v), left(l), right(r) { }
};

class BST {
private:
    Node* root;
    size_t m_size{};
public:
    BST() : root(nullptr), m_size(0) {}

    void insert(int val) {
        root = _insert(root, val);
        ++m_size;
    }

    Node* _insert(Node* nd, int val) {
        if (!nd) return new Node(val);
        if (val < nd->val) nd->left = _insert(nd->left, val);
        else nd->right = _insert(nd->right, val);
        return nd;
    }


    Node* _del(Node* nd, int val) {
        if (!nd) return nullptr;
        if (val < nd->val) nd->left = _del(nd->left, val);
        else if (val > nd->val) nd->right = _del(nd->right, val);
        else {
            if (!nd->left) {
                Node* ret = nd->right;
                delete nd;
                return ret;
            } else if (!nd->right) {
                Node* ret = nd->left;
                delete nd;
                return ret;
            }
            Node* suc = successor(nd);
            std::swap(suc->val, nd->val);
            nd->right = _del(nd->right, suc->val);
        }
        return nd;
    }

    void del(int val) {
        root = _del(root, val);
        --m_size;
    }

    bool search(int val) {
        return _search(root, val);
    }
    
    bool _search(Node* nd, int val) {
        if (!nd) return false;
        if (val > nd->val) return _search(nd->right, val);
        else if (val < nd->val) return _search(nd->left, val);
        return true;
    }

    size_t _getHeight(Node* nd) {
        if (!nd) return 0;
        return std::max(_getHeight(nd->left), _getHeight(nd->right)) + 1;
    }

    size_t getHeight() {
        return _getHeight(root);
    }


    Node* getMin() {
        return _getMin(root);
    }

    Node* _getMin(Node* nd) {
        while (nd && nd->left) nd = nd->left;
        return nd;
    }

    Node* getMax() {
        return _getMax(root);
    }

    Node* _getMax(Node* nd) {
        while (nd && nd->right) nd = nd->right;
        return nd;
    }
    
    Node* successor(Node* nd) {
        if (!nd) return nullptr;
        if (nd->right) return _getMin(nd->right);

        Node* succ = nullptr;
        Node* cur = root;
        while (cur) {
            if (nd->val < cur->val) {
                succ = cur;
                cur = cur->left;
            } else if (nd->val > cur->val)
                cur = cur->right;
            else break;
        }
        return succ;
    }

    Node* predecessor(Node* nd) {
        if (!nd) return nullptr;
        if (nd->left) return _getMax(nd->left);

        Node* pred = nullptr;
        Node* cur = root;
        while (cur) {
            if (nd->val > cur->val) {
                pred = cur;
                cur = cur->right;
            } else if (nd->val < cur->val)
                cur = cur->left;
            else break;
        }
        return pred;
    }
};