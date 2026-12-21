// Copyright 2026 Student

#ifndef LIB_ARRAY_QUEUE_ARRAYQUEUE_H_
#define LIB_ARRAY_QUEUE_ARRAYQUEUE_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class ArrayQueue {
 private:
  T* data;
  std::size_t limit;
  std::size_t head;
  std::size_t count;

 public:
  explicit ArrayQueue(std::size_t capacity = 5)
      : data(new T[capacity]), limit(capacity), head(0), count(0) {}

  ~ArrayQueue() { delete[] data; }

  ArrayQueue(const ArrayQueue& other) : ArrayQueue(other.limit) {
    for (std::size_t i = 0; i < other.count; ++i) {
      push(other.data[(other.head + i) % limit]);
    }
  }

  ArrayQueue& operator=(const ArrayQueue& other) {
    if (this != &other) {
      ArrayQueue temp(other);
      T* temp_ptr = data;
      data = temp.data;
      temp.data = temp_ptr;
      limit = temp.limit;
      head = temp.head;
      count = temp.count;
    }
    return *this;
  }

  void push(const T& value) {
    if (full()) {
      throw std::overflow_error("Queue is full");
    }
    data[(head + count) % limit] = value;
    ++count;
  }

  void pop() {
    if (empty()) {
      throw std::out_of_range("Queue is empty");
    }
    head = (head + 1) % limit;
    --count;
  }

  T& front() {
    if (empty()) throw std::out_of_range("Queue is empty");
    return data[head];
  }

  const T& front() const {
    if (empty()) throw std::out_of_range("Queue is empty");
    return data[head];
  }

  T& back() {
    if (empty()) throw std::out_of_range("Queue is empty");
    return data[(head + count - 1) % limit];
  }

  const T& back() const {
    if (empty()) throw std::out_of_range("Queue is empty");
    return data[(head + count - 1) % limit];
  }

  bool empty() const { return count == 0; }
  bool full() const { return count == limit; }
  std::size_t size() const { return count; }
  std::size_t capacity() const { return limit; }

  void clear() {
    head = 0;
    count = 0;
  }
};

#endif  // LIB_ARRAY_QUEUE_ARRAYQUEUE_H_
