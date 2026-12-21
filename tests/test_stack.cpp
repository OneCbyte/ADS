// Copyright 2026 Student

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "../lib_stack/Stack.h"

TEST(StaticStackTest, InitiallyEmpty) {
  StaticStack<int> stack;
  EXPECT_TRUE(stack.isEmpty());
  EXPECT_FALSE(stack.isFull());
  EXPECT_EQ(stack.size(), 0u);
  EXPECT_EQ(stack.capacity(), 5u);
}

TEST(StaticStackTest, PushAndTop) {
  StaticStack<int> stack;
  stack.push(42);
  EXPECT_FALSE(stack.isEmpty());
  EXPECT_EQ(stack.size(), 1u);
  EXPECT_EQ(stack.top(), 42);
}

TEST(StaticStackTest, LifoOrder) {
  StaticStack<int> stack;
  stack.push(10);
  stack.push(20);
  stack.push(30);
  EXPECT_EQ(stack.top(), 30);
  stack.pop();
  EXPECT_EQ(stack.top(), 20);
  stack.pop();
  EXPECT_EQ(stack.top(), 10);
  stack.pop();
  EXPECT_TRUE(stack.isEmpty());
}

TEST(StaticStackTest, BecomesFull) {
  StaticStack<int> stack;
  for (int i = 1; i <= 4; ++i) {
    stack.push(i);
  }
  EXPECT_FALSE(stack.isFull());
  stack.push(5);
  EXPECT_TRUE(stack.isFull());
  EXPECT_EQ(stack.size(), 5u);
}

TEST(StaticStackTest, ThrowOnOverflow) {
  StaticStack<int> stack;
  for (int i = 0; i < 5; ++i) {
    stack.push(i);
  }
  EXPECT_THROW(stack.push(999), std::overflow_error);
  EXPECT_EQ(stack.size(), 5u);
  EXPECT_EQ(stack.top(), 4);
}

TEST(StaticStackTest, ThrowOnUnderflowPop) {
  StaticStack<int> stack;
  EXPECT_THROW(stack.pop(), std::underflow_error);
}

TEST(StaticStackTest, ThrowOnEmptyTop) {
  StaticStack<int> stack;
  EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(StaticStackTest, ModifyTopElement) {
  StaticStack<int> stack;
  stack.push(5);
  stack.top() = 99;
  EXPECT_EQ(stack.top(), 99);
  EXPECT_EQ(stack.size(), 1u);
}

TEST(StaticStackTest, ClearStack) {
  StaticStack<int> stack;
  stack.push(1);
  stack.push(2);
  stack.push(3);
  stack.clear();
  EXPECT_TRUE(stack.isEmpty());
  EXPECT_EQ(stack.size(), 0u);
  EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(StaticStackTest, ConstStackAccess) {
  StaticStack<int> stack;
  stack.push(100);
  stack.push(200);
  const StaticStack<int>& view = stack;
  EXPECT_EQ(view.top(), 200);
  EXPECT_EQ(view.size(), 2u);
  EXPECT_FALSE(view.isEmpty());
}

TEST(StaticStackTest, SupportsString) {
  StaticStack<std::string> stack;
  stack.push("first");
  stack.push("second");
  EXPECT_EQ(stack.top(), "second");
  stack.pop();
  EXPECT_EQ(stack.top(), "first");
}

TEST(StaticStackTest, CustomCapacity) {
  StaticStack<int> stack(2);
  EXPECT_EQ(stack.capacity(), 2u);
  stack.push(10);
  stack.push(20);
  EXPECT_TRUE(stack.isFull());
  EXPECT_THROW(stack.push(30), std::overflow_error);
  stack.clear();
  EXPECT_EQ(stack.capacity(), 2u);
  EXPECT_FALSE(stack.isFull());
}

TEST(StaticStackTest, ZeroCapacity) {
  StaticStack<int> stack(0);
  EXPECT_TRUE(stack.isEmpty());
  EXPECT_TRUE(stack.isFull());
  EXPECT_THROW(stack.push(1), std::overflow_error);
}
