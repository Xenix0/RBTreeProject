#ifndef UNTITLED2_RBTREE_H
#define UNTITLED2_RBTREE_H
#include "Tree.h"

class RBTree : public Tree {
public:
    enum Color{RED, BLACK};

    struct RBNode : public Tree::Node{
        Color color;
        explicit RBNode(int a) : Tree::Node(a), color(RED) {}
    };
    RBTree() : Tree() {
        root = nullptr;
    }
    ~RBTree() override {
        clear_subtree(get_root());
        root = nullptr;
    }

    Node*  create_node(int data) override {
        return new RBNode(data);
    }

    void insert(int value) {
        RBNode* z = new RBNode(value);
        insert_bst(z);
        insert_fixup(z);
    }

private:
    RBNode* insert_bst(RBNode* z) {
        RBNode* y = nullptr;
        RBNode* x = (RBNode*)root;

        while (x != nullptr) {
            y = x;
            if (z->data < x->data)
                x = (RBNode*)x->left;
            else
                x = (RBNode*)x->right;
        }

        z->parent = y;

        if (!y)
            root = z;
        else if (z->data < y->data)
            y->left = z;
        else
            y->right = z;

        return z;
    }

    void rotate_left(RBNode* x) {
        RBNode* y = (RBNode*)x->right;

        x->right = y->left;
        if (y->left)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rotate_right(RBNode* y) {
        RBNode* x = (RBNode*)y->left;

        y->left = x->right;
        if (x->right)
            x->right->parent = y;

        x->parent = y->parent;

        if (y->parent == nullptr)
            root = x;
        else if (y == y->parent->left)
            y->parent->left = x;
        else
            y->parent->right = x;

        x->right = y;
        y->parent = x;
    }
    void insert_fixup(RBNode* z) {

        while (z->parent && ((RBNode*)z->parent)->color == RED) {
            RBNode* parent = (RBNode*)z->parent;
            RBNode* grand  = (RBNode*)parent->parent;

            // Родитель — левый потомок деда
            if (parent == grand->left) {
                RBNode* uncle = (RBNode*)grand->right;

                // Case 1: дядя красный
                if (uncle && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grand->color = RED;
                    z = grand;
                }
                // Case 2-3: дядя чёрный
                else {
                    if (z == parent->right) {
                        z = parent;
                        rotate_left(z);
                        parent = (RBNode*)z->parent;
                        grand  = (RBNode*)parent->parent;
                    }

                    parent->color = BLACK;
                    grand->color = RED;
                    rotate_right(grand);
                }
            }
            // родитель — правый потомок деда
            else {
                RBNode* uncle = (RBNode*)grand->left;

                // Case 1: дядя красный
                if (uncle && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grand->color = RED;
                    z = grand;
                }
                // Case 2-3: дядя чёрный
                else {
                    if (z == parent->left) {
                        z = parent;
                        rotate_right(z);
                        parent = (RBNode*)z->parent;
                        grand  = (RBNode*)parent->parent;
                    }

                    parent->color = BLACK;
                    grand->color = RED;
                    rotate_left(grand);
                }
            }
        }

        ((RBNode*)root)->color = BLACK;
    }

    void delete_node(int key) {
        RBNode* z = find_node_rb(key);
        if (!z) return;

        RBNode* y = z;
        RBNode* x;
        Color y_original_color = y->color;

        if (!z->left) {
            x = (RBNode*)z->right;
            transplant(z, (Tree::Node*)z->right);
        } else if (!z->right) {
            x = (RBNode*)z->left;
            transplant(z, (Tree::Node*)z->left);
        } else {
            y = minimum((RBNode*)z->right);
            y_original_color = y->color;
            x = (RBNode*)y->right;

            if (y->parent == z) {
                if (x) x->parent = y;
            } else {
                transplant(y, (Tree::Node*)y->right);
                y->right = z->right;
                if (y->right) y->right->parent = y;
            }

            transplant(z, (Tree::Node*)y);
            y->left = z->left;
            if (y->left) y->left->parent = y;
            y->color = z->color;
        }

        delete z;

        if (y_original_color == BLACK)
            delete_fixup(x);
    }

private:

    RBNode* find_node_rb(int key) {
        RBNode* cur = (RBNode*)root;
        while (cur) {
            if (key == cur->data) return cur;
            cur = (key < cur->data) ? (RBNode*)cur->left : (RBNode*)cur->right;
        }
        return nullptr;
    }

    RBNode* minimum(RBNode* node) {
        while (node->left) node = (RBNode*)node->left;
        return node;
    }

    void transplant(Tree::Node* u, Tree::Node* v) {
        if (!u->parent) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;

        if (v) v->parent = u->parent;
    }

    void delete_fixup(RBNode* x) {
        while (x != root && (!x || x->color == BLACK)) {
            if (x == x->parent->left) {
                RBNode* w = (RBNode*)x->parent->right;
                if (w && w->color == RED) {
                    w->color = BLACK;
                    ((RBNode*)x->parent)->color = RED;
                    rotate_left((RBNode*)x->parent);
                    w = (RBNode*)x->parent->right;
                }
                if ((!w->left || ((RBNode*)w->left)->color == BLACK) &&
                    (!w->right || ((RBNode*)w->right)->color == BLACK)) {
                    if (w) w->color = RED;
                    x = (RBNode*)x->parent;
                } else {
                    if (!w->right || ((RBNode*)w->right)->color == BLACK) {
                        if (w->left) ((RBNode*)w->left)->color = BLACK;
                        w->color = RED;
                        rotate_right(w);
                        w = (RBNode*)x->parent->right;
                    }
                    if (w) w->color = ((RBNode*)x->parent)->color;
                    ((RBNode*)x->parent)->color = BLACK;
                    if (w && w->right) ((RBNode*)w->right)->color = BLACK;
                    rotate_left((RBNode*)x->parent);
                    x = (RBNode*)root;
                }
            } else {
                RBNode* w = (RBNode*)x->parent->left;
                if (w && w->color == RED) {
                    w->color = BLACK;
                    ((RBNode*)x->parent)->color = RED;
                    rotate_right((RBNode*)x->parent);
                    w = (RBNode*)x->parent->left;
                }
                if ((!w->left || ((RBNode*)w->left)->color == BLACK) &&
                    (!w->right || ((RBNode*)w->right)->color == BLACK)) {
                    if (w) w->color = RED;
                    x = (RBNode*)x->parent;
                } else {
                    if (!w->left || ((RBNode*)w->left)->color == BLACK) {
                        if (w->right) ((RBNode*)w->right)->color = BLACK;
                        w->color = RED;
                        rotate_left(w);
                        w = (RBNode*)x->parent->left;
                    }
                    if (w) w->color = ((RBNode*)x->parent)->color;
                    ((RBNode*)x->parent)->color = BLACK;
                    if (w && w->left) ((RBNode*)w->left)->color = BLACK;
                    rotate_right((RBNode*)x->parent);
                    x = (RBNode*)root;
                }
            }
        }
        if (x) x->color = BLACK;
    }
};

#endif //UNTITLED2_RBTREE_H