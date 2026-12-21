// Copyright 2026 Student

#include <gtest/gtest.h>

#include <stdexcept>

#include "List.h"

// 1. Проверка создания пустого списка
TEST(ListTest, DefaultConstructorCreatesEmptyList) {
  List<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

// 2. Проверка вставки в конец и в начало (проверяем _head и _tail)
TEST(ListTest, PushBackAndPushFront) {
  List<int> list;
  list.push_back(10);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);
  EXPECT_EQ(list.size(), 1);

  list.push_back(20);
  list.push_front(5);
  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 5);
  EXPECT_EQ(list.back(), 20);
}

// 3. Проверка удаления с начала и с конца
TEST(ListTest, PopFrontAndPopBack) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  list.pop_front();
  EXPECT_EQ(list.front(), 2);
  EXPECT_EQ(list.size(), 2);

  list.pop_back();
  EXPECT_EQ(list.front(), 2);
  EXPECT_EQ(list.back(), 2);
  EXPECT_EQ(list.size(), 1);

  // Удаляем последний оставшийся элемент
  list.pop_back();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

// 4. Проверка очистки списка и повторного использования
TEST(ListTest, ClearAndReuse) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  list.clear();

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);

  // Проверяем, что после clear указатели _head и _tail корректно сбросились
  list.push_back(99);
  EXPECT_EQ(list.front(), 99);
  EXPECT_EQ(list.back(), 99);
  EXPECT_EQ(list.size(), 1);
}

// 5. Проверка исключений на пустом списке
TEST(ListTest, ThrowsExceptionOnEmptyList) {
  List<int> list;
  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
  EXPECT_THROW(list.pop_back(), std::out_of_range);
}

// 6. Проверка глубокого копирования (конструктор копирования)
TEST(ListTest, CopyConstructorDeepCopy) {
  List<int> list1;
  list1.push_back(10);
  list1.push_back(20);

  List<int> list2(list1);
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.front(), 10);
  EXPECT_EQ(list2.back(), 20);

  // Меняем копию — оригинал не должен измениться
  list2.front() = 500;
  list2.push_back(30);
  EXPECT_EQ(list1.front(), 10);
  EXPECT_EQ(list1.size(), 2);
}

// 7. Проверка оператора присваивания и самоприсваивания
TEST(ListTest, AssignmentOperator) {
  List<int> list1;
  list1.push_back(1);
  list1.push_back(2);

  List<int> list2;
  list2.push_back(99);

  list2 = list1;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 2);

  // Проверка самоприсваивания (не должно упасть)
  list2 = list2;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.front(), 1);
}
