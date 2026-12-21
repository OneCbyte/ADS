// Copyright 2026 Student

#ifndef LIB_QUEUE_QUEUE_H_
#define LIB_QUEUE_QUEUE_H_

#include <cstddef>
#include "../lib_list/List.h"

template <typename T>
class Queue {
 private:
  List<T> _data;

 public:
  Queue() = default;

  void push(const T& value) { _data.push_back(value); }
  void pop() { _data.pop_front(); }

  T& front() { return _data.front(); }
  const T& front() const { return _data.front(); }
  T& back() { return _data.back(); }
  const T& back() const { return _data.back(); }

  std::size_t size() const { return _data.size(); }
  bool empty() const { return _data.empty(); }
  void clear() { _data.clear(); }
};

#endif  // LIB_QUEUE_QUEUE_H_
