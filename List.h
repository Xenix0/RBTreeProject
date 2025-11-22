#pragma once
#include <iostream>
#include "Tree.h"

struct NodePtr {
    Tree::Node* data;
    NodePtr* prev;
    NodePtr* next;

    NodePtr(Tree::Node* value = nullptr) : data(value), prev(nullptr), next(nullptr) {}
};

class List
{
protected:

    NodePtr* head;
    NodePtr* tail;

public:
    List();
    ~List();

    void create_list(unsigned size);
    void add_to_list(Tree::Node* data);
    void remove_from_list(unsigned index);
    NodePtr* get_element(unsigned index);
    void clear();
    bool empty();
    void remove_tail();

};
