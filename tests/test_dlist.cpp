// Copyright 2026 Student

#include <gtest/gtest.h>
#include <algorithm>
#include <stdexcept>
#include <string>

#include "../lib_dlist/DList.h"

TEST(DoublyListTest, DefaultConstructorCreatesEmptyList) {
  DoublyList<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(DoublyListTest, PushFrontAndFrontBackAccess) {
  DoublyList<int> list;
  list.push_front(10);
  EXPECT_FALSE(list.empty());
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);

  list.push_front(20);
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 20);
  EXPECT_EQ(list.back(), 10);
}

TEST(DoublyListTest, PushBackAndFrontBackAccess) {
  DoublyList<int> list;
  list.push_back(10);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);

  list.push_back(20);
  list.push_back(30);
  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 30);
}

TEST(DoublyListTest, PopFrontUpdatesHeadAndPrevCorrectly) {
  DoublyList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  list.pop_front();
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 2);
  EXPECT_EQ(list.back(), 3);

  list.pop_front();
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 3);
  EXPECT_EQ(list.back(), 3);

  list.pop_front();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(DoublyListTest, PopBackUpdatesTailInConstantTime) {
  DoublyList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  list.pop_back();
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 2);

  list.pop_back();
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 1);

  list.pop_back();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(DoublyListTest, ThrowsOnEmptyAccessAndPop) {
  DoublyList<int> list;
  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
  EXPECT_THROW(list.pop_back(), std::out_of_range);

  const DoublyList<int>& const_list = list;
  EXPECT_THROW(const_list.front(), std::out_of_range);
  EXPECT_THROW(const_list.back(), std::out_of_range);
}

TEST(DoublyListTest, CopyConstructorCreatesDeepCopy) {
  DoublyList<int> original;
  original.push_back(10);
  original.push_back(20);

  DoublyList<int> copy(original);
  EXPECT_EQ(copy.size(), 2);
  EXPECT_EQ(copy.front(), 10);
  EXPECT_EQ(copy.back(), 20);

  copy.pop_front();
  copy.push_back(30);

  EXPECT_EQ(original.front(), 10);
  EXPECT_EQ(original.back(), 20);
  EXPECT_EQ(copy.front(), 20);
  EXPECT_EQ(copy.back(), 30);
}

TEST(DoublyListTest, AssignmentOperatorAndSelfAssignment) {
  DoublyList<int> list1;
  list1.push_back(1);
  list1.push_back(2);

  DoublyList<int> list2;
  list2.push_back(99);

  list2 = list1;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 2);

  list2 = list2;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 2);
}

TEST(DoublyListTest, ClearResetsListAndAllowsReuse) {
  DoublyList<std::string> list;
  list.push_back("first");
  list.push_back("second");

  list.clear();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);

  list.push_front("new");
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), "new");
  EXPECT_EQ(list.back(), "new");
}
