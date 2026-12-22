// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../StackOnMassLib/StackOnMass.hpp"

using StackOnMass::TStackOnMass;

TEST(StackConstructor, ValidAndInvalidCapacity) {
  TStackOnMass<int> default_stack;
  EXPECT_EQ(default_stack.capacity(), static_cast<size_t>(10));
  EXPECT_EQ(default_stack.size(), static_cast<size_t>(0));
  EXPECT_TRUE(default_stack.is_empty());
  EXPECT_FALSE(default_stack.is_full());

  TStackOnMass<int> custom_stack(100);
  EXPECT_EQ(custom_stack.capacity(), static_cast<size_t>(100));

  TStackOnMass<int> single_stack(1);
  EXPECT_EQ(single_stack.capacity(), static_cast<size_t>(1));

  ASSERT_THROW(TStackOnMass<int> bad(0), std::invalid_argument);
}

TEST(StackCopyAndAssign, DeepCopyAndAssignment) {
  // Копирование пустого стека.
  TStackOnMass<int> empty(5);
  TStackOnMass<int> empty_copy(empty);
  EXPECT_TRUE(empty_copy.is_empty());
  EXPECT_FALSE(empty_copy.is_full());
  EXPECT_EQ(empty_copy.capacity(), static_cast<size_t>(5));

  // Копирование полного стека и независимость копии.
  TStackOnMass<int> original(3);
  original.push(10);
  original.push(20);
  original.push(30);

  TStackOnMass<int> copy(original);
  EXPECT_TRUE(copy.is_full());
  EXPECT_EQ(copy.pop(), 30);
  copy.push(99);
  EXPECT_EQ(original.top(), 30);
  EXPECT_EQ(copy.top(), 99);
  EXPECT_EQ(copy.pop(), 99);
  EXPECT_EQ(copy.pop(), 20);
  EXPECT_EQ(copy.pop(), 10);
  EXPECT_TRUE(copy.is_empty());

  // Присваивание с разной и одинаковой вместимостью, цепочка.
  TStackOnMass<int> b(2);
  TStackOnMass<int> c(5);
  c = b = original;
  EXPECT_EQ(b.capacity(), static_cast<size_t>(3));
  EXPECT_EQ(c.capacity(), static_cast<size_t>(3));
  b.pop();
  EXPECT_EQ(original.top(), 30);
  EXPECT_EQ(b.top(), 20);
  EXPECT_EQ(c.top(), 30);

  // Самоприсваивание.
  original = original;
  EXPECT_EQ(original.size(), static_cast<size_t>(3));
  EXPECT_EQ(original.top(), 30);

  // Присваивание пустого стека непустому.
  b = empty;
  EXPECT_TRUE(b.is_empty());
  EXPECT_EQ(b.size(), static_cast<size_t>(0));
  EXPECT_EQ(b.capacity(), static_cast<size_t>(5));
}

TEST(StackPushPop, LIFOAndReuse) {
  TStackOnMass<int> s(3);
  s.push(1);
  s.push(2);
  EXPECT_EQ(s.pop(), 2);

  s.push(3);
  s.push(4);
  EXPECT_TRUE(s.is_full());
  EXPECT_EQ(s.pop(), 4);
  EXPECT_EQ(s.pop(), 3);
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());

  // Повторное заполнение после опустошения.
  s.push(10);
  s.push(20);
  EXPECT_EQ(s.pop(), 20);
  EXPECT_EQ(s.pop(), 10);
  EXPECT_TRUE(s.is_empty());
}

TEST(StackPushPop, OverflowAndUnderflow) {
  TStackOnMass<int> s(2);
  ASSERT_THROW(s.pop(), std::underflow_error);
  s.push(1);
  s.push(2);
  ASSERT_THROW(s.push(3), std::overflow_error);

  TStackOnMass<int> one(1);
  one.push(42);
  ASSERT_THROW(one.push(43), std::overflow_error);
  EXPECT_EQ(one.pop(), 42);
  ASSERT_THROW(one.pop(), std::underflow_error);
}

TEST(StackTop, MutableAndConstAccess) {
  TStackOnMass<int> s(5);
  const TStackOnMass<int>& cs = s;
  ASSERT_THROW(s.top(), std::underflow_error);
  ASSERT_THROW(cs.top(), std::underflow_error);

  s.push(7);
  s.push(14);
  EXPECT_EQ(cs.top(), 14);
  EXPECT_EQ(s.top(), 14);
  EXPECT_EQ(s.size(), static_cast<size_t>(2));

  s.top() = 999;
  EXPECT_EQ(cs.top(), 999);
  EXPECT_EQ(s.pop(), 999);
  EXPECT_EQ(s.pop(), 7);
}

TEST(StackState, EmptyFullSizeAndCapacity) {
  TStackOnMass<int> s(2);
  EXPECT_TRUE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.size(), static_cast<size_t>(0));
  EXPECT_EQ(s.capacity(), static_cast<size_t>(2));

  s.push(1);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.size(), static_cast<size_t>(1));

  s.push(2);
  EXPECT_FALSE(s.is_empty());
  EXPECT_TRUE(s.is_full());
  EXPECT_EQ(s.size(), static_cast<size_t>(2));

  s.pop();
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.size(), static_cast<size_t>(1));

  s.pop();
  EXPECT_TRUE(s.is_empty());
  EXPECT_EQ(s.size(), static_cast<size_t>(0));
}

TEST(StackTypes, WorksWithCharDoubleAndString) {
  TStackOnMass<char> cs(3);
  cs.push('a');
  cs.push('b');
  EXPECT_EQ(cs.top(), 'b');
  EXPECT_EQ(cs.pop(), 'b');
  EXPECT_EQ(cs.pop(), 'a');

  TStackOnMass<double> ds(3);
  ds.push(3.14);
  ds.push(2.71);
  EXPECT_DOUBLE_EQ(ds.pop(), 2.71);
  EXPECT_DOUBLE_EQ(ds.pop(), 3.14);

  TStackOnMass<std::string> ss(3);
  ss.push("hello");
  ss.push("world");
  EXPECT_EQ(ss.top(), "world");
  EXPECT_EQ(ss.pop(), "world");
  EXPECT_EQ(ss.pop(), "hello");
}
