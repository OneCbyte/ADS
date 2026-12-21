// Copyright 2026 Student

#ifndef LIB_STACK_ARR_STACK_H_
#define LIB_STACK_ARR_STACK_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class StaticStack {
 private:
  T* data;
  std::size_t limit;
  std::size_t count;

 public:
  explicit StaticStack(std::size_t capacity = 5)
      : data(new T[capacity]), limit(capacity), count(0) {}

  ~StaticStack() { delete[] data; }

  StaticStack(const StaticStack& other) : StaticStack(other.limit) {
    for (std::size_t i = 0; i < other.count; ++i) {
      push(other.data[i]);
    }
  }

  StaticStack& operator=(const StaticStack& other) {
    if (this != &other) {
      StaticStack temp(other);
      T* temp_ptr = data;
      data = temp.data;
      temp.data = temp_ptr;
      limit = other.limit;
      count = other.count;
    }
    return *this;
  }

  void push(const T& value) {
    if (isFull()) {
      throw std::overflow_error("Stack is full");
    }
    data[count] = value;
    ++count;
  }

  void pop() {
    if (isEmpty()) {
      throw std::underflow_error("Stack is empty");
    }
    --count;
  }

  T& top() {
    if (isEmpty()) {
      throw std::out_of_range("Stack is empty");
    }
    return data[count - 1];
  }

  const T& top() const {
    if (isEmpty()) {
      throw std::out_of_range("Stack is empty");
    }
    return data[count - 1];
  }

  bool isEmpty() const { return count == 0; }
  bool isFull() const { return count == limit; }
  std::size_t size() const { return count; }
  std::size_t capacity() const { return limit; }
  void clear() { count = 0; }
};

#endif  // LIB_STACK_ARR_STACK_H_
