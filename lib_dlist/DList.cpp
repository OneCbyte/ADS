// Copyright 2026 Student

#include "../lib_dlist/DList.h"

// Реализация узла TNode

template <class T>
TNode<T>::TNode(const T& value, TNode* prev_node, TNode* next_node)
    : data(value), prev(prev_node), next(next_node) {}

// Реализация двусвязного списка DoublyList

template <class T>
DoublyList<T>::DoublyList() : _head(nullptr), _tail(nullptr), _size(0) {}

template <class T>
DoublyList<T>::DoublyList(const DoublyList& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
    TNode<T>* curr = other._head;
    while (curr != nullptr) {
        push_back(curr->data);
        curr = curr->next;
    }
}

template <class T>
DoublyList<T>& DoublyList<T>::operator=(const DoublyList& other) {
    if (this != &other) {
        clear();
        TNode<T>* curr = other._head;
        while (curr != nullptr) {
            push_back(curr->data);
            curr = curr->next;
        }
    }
    return *this;
}

template <class T>
DoublyList<T>::~DoublyList() {
    clear();
}

template <class T>
void DoublyList<T>::push_front(const T& value) {
    TNode<T>* new_node = new TNode<T>(value, nullptr, _head);
    if (_head != nullptr) {
        _head->prev = new_node;
    }
    else {
        _tail = new_node;
    }
    _head = new_node;
    ++_size;
}

template <class T>
void DoublyList<T>::push_back(const T& value) {
    TNode<T>* new_node = new TNode<T>(value, _tail, nullptr);
    if (_tail != nullptr) {
        _tail->next = new_node;
    }
    else {
        _head = new_node;
    }
    _tail = new_node;
    ++_size;
}

template <class T>
void DoublyList<T>::pop_front() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    TNode<T>* temp = _head;
    _head = _head->next;
    if (_head != nullptr) {
        _head->prev = nullptr;
    }
    else {
        _tail = nullptr;
    }
    delete temp;
    --_size;
}

template <class T>
void DoublyList<T>::pop_back() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    TNode<T>* temp = _tail;
    _tail = _tail->prev;
    if (_tail != nullptr) {
        _tail->next = nullptr;
    }
    else {
        _head = nullptr;
    }
    delete temp;
    --_size;
}

template <class T>
T& DoublyList<T>::front() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _head->data;
}

template <class T>
const T& DoublyList<T>::front() const {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _head->data;
}

template <class T>
T& DoublyList<T>::back() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _tail->data;
}

template <class T>
const T& DoublyList<T>::back() const {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _tail->data;
}

template <class T>
size_t DoublyList<T>::size() const {
    return _size;
}

template <class T>
bool DoublyList<T>::empty() const {
    return _size == 0;
}

template <class T>
void DoublyList<T>::clear() {
    while (_head != nullptr) {
        TNode<T>* temp = _head;
        _head = _head->next;
        delete temp;
    }
    _tail = nullptr;
    _size = 0;
}

template class DoublyList<int>;
template class DoublyList<double>;
template class DoublyList<char>;
template class DoublyList<float>;
template class DoublyList<std::string>;
