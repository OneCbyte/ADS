// Copyright 2026 Student

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "../lib_queue/Queue.h"

TEST(QueueTest, DefaultConstructorIsEmpty) {
  Queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, PushAndPopFifoOrder) {
  Queue<int> q;
  q.push(10);
  q.push(20);
  q.push(30);

  EXPECT_EQ(q.size(), 3u);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 30);

  q.pop();
  EXPECT_EQ(q.front(), 20);
  EXPECT_EQ(q.size(), 2u);

  q.pop();
  EXPECT_EQ(q.front(), 30);
  EXPECT_EQ(q.back(), 30);
  EXPECT_EQ(q.size(), 1u);

  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueTest, ThrowsOnEmptyQueue) {
  Queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
  EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(QueueTest, ClearAndReuse) {
  Queue<int> q;
  q.push(1);
  q.push(2);
  q.clear();

  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);

  q.push(42);
  EXPECT_EQ(q.front(), 42);
  EXPECT_EQ(q.back(), 42);
}

TEST(QueueTest, CopyConstructorAndAssignment) {
  Queue<int> q1;
  q1.push(100);
  q1.push(200);

  Queue<int> q2(q1);
  q2.pop();
  EXPECT_EQ(q2.front(), 200);
  EXPECT_EQ(q1.front(), 100);

  Queue<int> q3;
  q3 = q1;
  EXPECT_EQ(q3.size(), 2u);
  EXPECT_EQ(q3.front(), 100);
}

TEST(QueueTest, SupportsStringAndConstAccess) {
  Queue<std::string> q;
  q.push("first");
  q.push("second");
  const Queue<std::string>& view = q;
  EXPECT_EQ(view.front(), "first");
  EXPECT_EQ(view.back(), "second");
}
