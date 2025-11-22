# include <iostream>
#include <string>
#include <iomanip>
#include "Tree.h"
#include "Stack.h"
#include "RBTree.h"
#include <fstream>

std::string preorder_iter_str(Tree::Node* root) {
    if (!root) return "";

    Stack st;
    st.push(root);

    std::string out;

    while (!st.empty()) {
        Tree::Node* cur = st.top();
        st.pop();

        out += std::to_string(cur->data) + " ";

        if (cur->right) st.push(cur->right);
        if (cur->left)  st.push(cur->left);
    }
    return out;
}

std::string inorder_iter_str(Tree::Node* root) {
    Stack st;
    std::string out;
    Tree::Node* cur = root;

    while (cur || !st.empty()) {
        while (cur) {
            st.push(cur);
            cur = cur->left;
        }

        cur = st.top();
        st.pop();

        out += std::to_string(cur->data) + " ";

        cur = cur->right;
    }
    return out;
}

std::string postorder_iter_str(Tree::Node* root) {
    if (!root) return "";

    Stack st;
    std::string out;

    Tree::Node* cur = root;
    Tree::Node* lastVisited = nullptr;

    while (cur || !st.empty()) {
        if (cur) {
            st.push(cur);
            cur = cur->left;
        } else {
            Tree::Node* top = st.top();

            if (top->right && lastVisited != top->right) {
                cur = top->right;
            } else {
                out += std::to_string(top->data) + " ";
                lastVisited = top;
                st.pop();
            }
        }
    }
    return out;
}

class Queue : private List {
public:
    void push(Tree::Node* value) {
        this->add_to_list(value);
    }

    void pop() {
        if (!empty()) remove_from_list(0);
    }

    Tree::Node* front() {
        if (empty()) throw std::out_of_range("Queue is empty!");
        return head->data;
    }

    bool empty() {
        return List::empty();
    }
};

std::string bfs_iter_str(Tree::Node* root) {
    if (!root) return "";

    Queue q;
    q.push(root);

    std::string out;

    while (!q.empty()) {
        Tree::Node* cur = q.front();
        q.pop();

        out += std::to_string(cur->data) + " ";

        if (cur->left)  q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }

    return out;
}

void insert_all(Tree::Node* node, RBTree& rbt) {
    if (!node) return;

    rbt.insert(node->data);     // вставка в RBTree
    insert_all(node->left, rbt);
    insert_all(node->right, rbt);
}

static void print(Tree::Node* root, int indent = 0) {
    if (!root) return;

    if (root->right)
        print(root->right, indent + 4);

    if (indent) std::cout << std::setw(indent) << ' ';

    std::cout << root->data << "\n";

    if (root->left)
        print(root->left, indent + 4);
}

static void printRB(RBTree::RBNode* root, int indent = 0) {
    if (!root) return;

    if (root->right)
        printRB((RBTree::RBNode*)root->right, indent + 6);

    if (indent) std::cout << std::setw(indent) << ' ';
    
    char c = (root->color == RBTree::RED) ? 'R' : 'B';
    std::cout << root->data << "(" << c << ")" << "\n";

    if (root->left)
        printRB((RBTree::RBNode*)root->left, indent + 6);
}

int main() {
    std::string filepath;
    std::cout << "Input path to file: ";//C:\\tree_input.txt
    std::getline(std::cin, filepath); // читаем путь с пробелами

    std::ifstream fin(filepath);
    if (!fin) {
        std::cerr << "Error: file is not found " << filepath << "\n";
        return 1;
    }

    std::string line;
    std::getline(fin, line);
    fin.close();

    std::cout << "Information from file:\n" << line << "\n";

    Tree t;

    Tree::Node* root = nullptr;
    try {
        root = t.parsing_tree(line);
    } catch (...) {
        std::cerr << "Error: Incorrect bracket tree notation.\n";
        return 1;
    }

    if (!root) {
        std::cerr << "Error: tree is empty.\n";
        return 1;
    }

    std::cout << "Original tree:\n";
    print(root);

    RBTree rbt;
    insert_all(root, rbt);

    std::cout << "\nRed-Black Tree:\n";
    printRB((RBTree::RBNode*)rbt.get_root());

    std::cout << "\nTraverse Red-Black Tree:\n";
    std::cout << "BFS: " << bfs_iter_str(rbt.get_root()) << "\n";
    std::cout << "Preorder: " << preorder_iter_str(rbt.get_root()) << "\n";
    std::cout << "Inorder: " << inorder_iter_str(rbt.get_root()) << "\n";
    std::cout << "Postorder: " << postorder_iter_str(rbt.get_root()) << "\n";

    return 0;
}