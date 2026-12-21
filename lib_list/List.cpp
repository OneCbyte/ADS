#include "List.h"

//Реализация узла TNode 

template <class T>
TNode<T>::TNode(const T& value, TNode* next_node)
    : data(value), next(next_node) {}

//Реализация списка List

template <class T>
List<T>::List() : _head(nullptr), _tail(nullptr), _size(0) {}

template <class T>
List<T>::List(const List& other) : _head(nullptr), _tail(nullptr), _size(0) {
    TNode<T>* curr = other._head;
    while (curr != nullptr) {
        push_back(curr->data);
        curr = curr->next;
    }
}

template <class T>
List<T>& List<T>::operator=(const List& other) {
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
List<T>::~List() {
    clear();
}

template <class T>
void List<T>::push_front(const T& value) {
    TNode<T>* new_node = new TNode<T>(value, _head);
    _head = new_node;
    if (_tail == nullptr) {
        _tail = _head;
    }
    ++_size;
}

template <class T>
void List<T>::push_back(const T& value) {
    TNode<T>* new_node = new TNode<T>(value, nullptr);
    if (_tail == nullptr) {
        _head = new_node;
        _tail = new_node;
    }
    else {
        _tail->next = new_node;
        _tail = new_node;
    }
    ++_size;
}

template <class T>
void List<T>::pop_front() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    TNode<T>* temp = _head;
    _head = _head->next;
    delete temp;
    --_size;

    if (_size == 0) {
        _tail = nullptr;
    }
}

template <class T>
void List<T>::pop_back() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    if (_head == _tail) {
        delete _head;
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        return;
    }

    TNode<T>* curr = _head;
    while (curr->next != _tail) {
        curr = curr->next;
    }
    delete _tail;
    _tail = curr;
    _tail->next = nullptr;
    --_size;
}

template <class T>
T& List<T>::front() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _head->data;
}

template <class T>
const T& List<T>::front() const {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _head->data;
}

template <class T>
T& List<T>::back() {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _tail->data;
}

template <class T>
const T& List<T>::back() const {
    if (empty()) {
        throw std::out_of_range("List is empty");
    }
    return _tail->data;
}

template <class T>
size_t List<T>::size() const {
    return _size;
}

template <class T>
bool List<T>::empty() const {
    return _size == 0;
}

template <class T>
void List<T>::clear() {
    while (_head != nullptr) {
        TNode<T>* temp = _head;
        _head = _head->next;
        delete temp;
    }
    _tail = nullptr;
    _size = 0;
}

template class List<int>;
template class List<double>;
template class List<char>;
template class List<float>;
template class List<std::string>;