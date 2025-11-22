//
// Created by User on 19.11.2025.
//
#include <string>
#include <iostream>
#ifndef UNTITLED2_TREE_H
#define UNTITLED2_TREE_H

class Tree {
public:
    struct Node {
        int data;
        Node* parent;
        Node* left;
        Node* right;

        explicit Node(int a): data(a), parent(nullptr), left(nullptr), right(nullptr){}
    };
protected:
    Node* root;

public:
    Tree() : root(nullptr) {}
    void clear_subtree(Node* x) {
        if (!x) return;
        clear_subtree(x->left);
        clear_subtree(x->right);
        delete x;
    }

    virtual ~Tree() {
        clear_subtree(root);
        root = nullptr;
    };
    virtual Node* create_node(int data) {
        return new Node(data);
    }

    Node* get_root() {
        return root;
    }

    static void skip_spaces(const std::string& s, int& pos) {
        while (pos < (int)s.size() && std::isspace((unsigned char)s[pos])) {
            pos++;
        }
    }

    static int parse_number(std::string& s, int& pos) {
        skip_spaces(s, pos);
        if (pos >= (int)s.size()) {
            std::cout << "Expected number" << std::endl;
        }
        int sign = 1;
        if (s[pos] == '-') {
            sign = -1;
            pos++;
        }
        if (pos >= (int)s.size() || !std::isdigit((unsigned char)s[pos])) {
            std::cout << "Invalid number format" << std::endl;
        }

        int num = 0;
        while (pos < (int)s.size() && std::isdigit((unsigned char)s[pos])) {
            num = num * 10 + (s[pos] - '0');
            pos++;
        }
        return num * sign;
    }

    Node* parsing_subtree(std::string& s, int& pos) {
        skip_spaces(s, pos);
        if (pos >= (int)s.size() || s[pos] != '(') {
            std::cout << "Expected '(' " << std::endl;
        }
        pos++;
        skip_spaces(s, pos);

        if (pos < (int)s.size() && s[pos] == ')') {
            pos++;
            return nullptr;
        }

        int value = parse_number(s, pos);
        Node* node = new Node(value);

        skip_spaces(s, pos);
        if (pos < (int)s.size() && s[pos] == '(') {
            node->left = parsing_subtree(s, pos);
            if (node->left) {
                node->left->parent = node;
            }
        }

        skip_spaces(s, pos);
        if (pos < (int)s.size() && s[pos] == '(') {
            node->right = parsing_subtree(s, pos);
            if (node->right) {
                node->right->parent = node;
            }
        }

        skip_spaces(s, pos);
        if (pos >= (int)s.size() || s[pos] != ')') {
            std::cout << "Expected ')' " << std::endl;
        }
        pos++;
        return node;
    }
    Node* parsing_tree(std::string& s) {
        int pos = 0;
        Node* root;
        root = parsing_subtree(s, pos);
        skip_spaces(s, pos);
        if (pos != (int)s.size()) {
            std::cout << "Extra characters after tree" << std::endl;
        }
        return root;
    };

    Node* find_node(int key) {
        return find_node_recursive(root, key);
    }

    Node* find_node_recursive(Node* x, int key) {
        if (!x) return nullptr;
        if (x->data == key) return x;

        Node* l = find_node_recursive(x->left, key);
        if (l) return l;

        return find_node_recursive(x->right, key);
    }


};
#endif //UNTITLED2_TREE_H