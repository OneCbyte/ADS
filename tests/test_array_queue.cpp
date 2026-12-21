// Copyright 2026 Student

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "../lib_array_queue/ArrayQueue.h"

TEST(ArrayQueueTest, EmptyQueue) {
  ArrayQueue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.capacity(), 5u);
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
  EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(ArrayQueueTest, WrapsWithoutChangingOrder) {
  ArrayQueue<int> q(3);
  q.push(1);
  q.push(2);
  q.push(3);
  EXPECT_THROW(q.push(4), std::overflow_error);
  q.pop();
  q.push(4);
  EXPECT_TRUE(q.full());
  EXPECT_EQ(q.back(), 4);
  for (int expected = 2; expected <= 4; ++expected) {
    EXPECT_EQ(q.front(), expected);
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(ArrayQueueTest, CopiesWrappedStringQueue) {
  ArrayQueue<std::string> q(2);
  q.push("first");
  q.push("second");
  q.pop();
  q.push("third");
  const ArrayQueue<std::string> duplicate(q);
  ArrayQueue<std::string> assigned;
  assigned = q;
  q.front() = "changed";
  EXPECT_EQ(duplicate.front(), "second");
  EXPECT_EQ(duplicate.back(), "third");
  EXPECT_EQ(assigned.front(), "second");
  EXPECT_EQ(assigned.capacity(), 2u);
}

TEST(ArrayQueueTest, ClearAndReuse) {
  ArrayQueue<int> q(1);
  q.push(7);
  q.clear();
  EXPECT_EQ(q.size(), 0u);
  q.push(8);
  EXPECT_EQ(q.front(), 8);
}

TEST(ArrayQueueTest, ZeroCapacity) {
  ArrayQueue<int> q(0);
  EXPECT_TRUE(q.empty());
  EXPECT_TRUE(q.full());
  EXPECT_THROW(q.push(1), std::overflow_error);
}
