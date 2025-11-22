#pragma once
#include "List.h"
#include <exception>

class Stack : private List {
public:
    void push(Tree::Node *value) {
        this->add_to_list(value); // O(1)
    }

    void pop() {
        if (this->empty()) return;
        this->remove_tail();     // теперь O(1)
    }

    Tree::Node *top() {
        if (this->empty())
            throw std::out_of_range("Stack is empty!");
        return this->tail->data;
    }

    bool empty() {
        return List::empty();
    }
};
