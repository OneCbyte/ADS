// Copyright 2026 Student

#ifndef LIB_STACK_STACK_H_
#define LIB_STACK_STACK_H_

#include <cstddef>
#include <stdexcept>
#include "../lib_list/List.h"

template <typename T>
class StaticStack {
 private:
  std::size_t capacity_;
  List<T> data;

 public:
  explicit StaticStack(std::size_t capacity = 5) : capacity_(capacity) {}

  void push(const T& value) {
    if (isFull()) {
      throw std::overflow_error("Stack is full");
    }
    data.push_front(value);
  }

  void pop() {
    if (isEmpty()) {
      throw std::underflow_error("Cannot pop from an empty stack");
    }
    data.pop_front();
  }

  T& top() {
    if (isEmpty()) {
      throw std::out_of_range("Empty stack has no top element");
    }
    return data.front();
  }

  const T& top() const {
    if (isEmpty()) {
      throw std::out_of_range("Empty stack has no top element");
    }
    return data.front();
  }

  bool isEmpty() const { return data.empty(); }
  bool isFull() const { return data.size() == capacity_; }
  std::size_t size() const { return data.size(); }
  std::size_t capacity() const { return capacity_; }
  void clear() { data.clear(); }
};

#endif  // LIB_STACK_STACK_H_
