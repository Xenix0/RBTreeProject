#pragma once
#include "List.h"
#include <stdexcept>

List::List() {
    head = nullptr;
    tail = nullptr;
}

List::~List() {
    clear();
}

void List::clear() {
    NodePtr* current = this->head;

    while (current) {
        NodePtr* next = current->next;
        delete current;
        current = next;
    }
    this->head = nullptr;
    this->tail = nullptr;
}

void List::create_list(unsigned size) {
    clear();

    if (size == 0) return;


    head = new NodePtr();
    NodePtr* cabanchik = head;

    for (unsigned i = 1; i < size; i++) {
        NodePtr* new_node = new NodePtr();
        cabanchik->next = new_node;
        new_node->prev = cabanchik;
        cabanchik = new_node;
    }
    tail = cabanchik;
}

void List::add_to_list(Tree::Node* data) {
    NodePtr* new_node = new NodePtr(data);

    if (!head) {
        head = tail = new_node;
        return;
    }

    tail->next = new_node;
    new_node->prev = tail;
    tail = new_node;
}


void List::remove_from_list(unsigned index) {
    if (!head) return;

    NodePtr* current = head;
    for (unsigned i = 0; current && i < index; ++i)
        current = current->next;

    if (!current) return;

    if (current->prev)
        current->prev->next = current->next;
    else {
        head = current->next;
    }

    if (current->next)
        current->next->prev = current->prev;
    else {
        tail = current->prev;
    }

    delete current;
}

NodePtr* List::get_element(unsigned index) {
    NodePtr* current = head;
    for (unsigned i = 0; current && i < index; ++i)
        current = current->next;
    return current;
}

bool List::empty() {
    return this->head == nullptr;
}

void List::remove_tail() {
    if (!tail) return;

    NodePtr* t = tail;

    if (head == tail) {
        // один элемент в списке
        head = tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
    }
    delete t;
}
