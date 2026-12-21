// Copyright 2026 Student

#ifndef LIB_DLIST_DLIST_H_
#define LIB_DLIST_DLIST_H_

#include <cstddef>
#include <stdexcept>
#include <string>

template <class T>
struct TNode {
    T data;
    TNode* prev;
    TNode* next;
    explicit TNode(const T& value = T(), TNode* prev_node = nullptr,
        TNode* next_node = nullptr);
};

template <class T>
class DoublyList {
private:
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;

public:
    DoublyList();
    DoublyList(const DoublyList& other);
    DoublyList& operator=(const DoublyList& other);
    ~DoublyList();

    void push_front(const T& value);
    void push_back(const T& value);
    void pop_front();
    void pop_back();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    size_t size() const;
    bool empty() const;
    void clear();
};


#endif  // LIB_DLIST_DLIST_H_
