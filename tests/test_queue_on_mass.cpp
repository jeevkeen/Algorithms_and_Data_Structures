// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <string>

#include "../QueueOnMassLib/QueueOnMass.hpp"

using QueueOnMass::TQueueOnMass;

// ============================================================
//  Конструкторы
// ============================================================

TEST(QueueConstructor, DefaultCapacity) {
  ASSERT_NO_THROW(TQueueOnMass<int> q);
  TQueueOnMass<int> q;
  EXPECT_EQ(q.capacity(), static_cast<size_t>(10));
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());
}

TEST(QueueConstructor, CustomCapacity) {
  ASSERT_NO_THROW(TQueueOnMass<int> q(100));
  TQueueOnMass<int> q(100);
  EXPECT_EQ(q.capacity(), static_cast<size_t>(100));
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
}

TEST(QueueConstructor, CapacityOne) {
  ASSERT_NO_THROW(TQueueOnMass<int> q(1));
  TQueueOnMass<int> q(1);
  EXPECT_EQ(q.capacity(), static_cast<size_t>(1));
}

TEST(QueueConstructor, ZeroCapacityThrows) {
  ASSERT_THROW(TQueueOnMass<int> q(0), std::invalid_argument);
}

// ============================================================
//  Копирующий конструктор
// ============================================================

TEST(QueueCopyConstructor, CopiesAllElementsInFIFOOrder) {
  TQueueOnMass<int> original(5);
  original.push(10);
  original.push(20);
  original.push(30);

  TQueueOnMass<int> copy(original);

  EXPECT_EQ(copy.size(), static_cast<size_t>(3));
  EXPECT_EQ(copy.capacity(), static_cast<size_t>(5));
  EXPECT_EQ(copy.pop(), 10);
  EXPECT_EQ(copy.pop(), 20);
  EXPECT_EQ(copy.pop(), 30);
  EXPECT_TRUE(copy.is_empty());
}

TEST(QueueCopyConstructor, CopyIsIndependent) {
  TQueueOnMass<int> original(5);
  original.push(1);
  original.push(2);

  TQueueOnMass<int> copy(original);
  copy.pop();
  copy.push(3);

  EXPECT_EQ(original.size(), static_cast<size_t>(2));
  EXPECT_EQ(original.front(), 1);
  EXPECT_EQ(original.back(), 2);

  EXPECT_EQ(copy.size(), static_cast<size_t>(2));
  EXPECT_EQ(copy.front(), 2);
  EXPECT_EQ(copy.back(), 3);
}

TEST(QueueCopyConstructor, CopyEmptyQueue) {
  TQueueOnMass<int> original(5);
  TQueueOnMass<int> copy(original);

  EXPECT_TRUE(copy.is_empty());
  EXPECT_FALSE(copy.is_full());
  EXPECT_EQ(copy.size(), static_cast<size_t>(0));
  EXPECT_EQ(copy.capacity(), static_cast<size_t>(5));
}

TEST(QueueCopyConstructor, CopyFullQueue) {
  TQueueOnMass<int> original(3);
  original.push(1);
  original.push(2);
  original.push(3);

  TQueueOnMass<int> copy(original);

  EXPECT_TRUE(copy.is_full());
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 3);
}

TEST(QueueCopyConstructor, CopyWrappedQueue) {
  TQueueOnMass<int> original(3);
  original.push(1);
  original.push(2);
  original.push(3);
  EXPECT_EQ(original.pop(), 1);
  EXPECT_EQ(original.pop(), 2);
  original.push(4);
  original.push(5);

  TQueueOnMass<int> copy(original);

  EXPECT_TRUE(copy.is_full());
  EXPECT_EQ(copy.pop(), 3);
  EXPECT_EQ(copy.pop(), 4);
  EXPECT_EQ(copy.pop(), 5);
  EXPECT_TRUE(copy.is_empty());

  // оригинал не затронут
  EXPECT_EQ(original.front(), 3);
  EXPECT_EQ(original.back(), 5);
}

// ============================================================
//  Оператор присваивания
// ============================================================

TEST(QueueAssignment, AssignCopiesElementsAndCapacity) {
  TQueueOnMass<int> a(5);
  a.push(100);
  a.push(200);

  TQueueOnMass<int> b(3);
  b.push(999);

  b = a;

  EXPECT_EQ(b.capacity(), static_cast<size_t>(5));
  EXPECT_EQ(b.size(), static_cast<size_t>(2));
  EXPECT_EQ(b.pop(), 100);
  EXPECT_EQ(b.pop(), 200);
  EXPECT_TRUE(b.is_empty());
}

TEST(QueueAssignment, AssignIsIndependent) {
  TQueueOnMass<int> a(5);
  a.push(1);

  TQueueOnMass<int> b(3);
  b = a;
  b.push(2);

  EXPECT_EQ(a.size(), static_cast<size_t>(1));
  EXPECT_EQ(a.front(), 1);
  EXPECT_EQ(a.back(), 1);

  EXPECT_EQ(b.size(), static_cast<size_t>(2));
  EXPECT_EQ(b.front(), 1);
  EXPECT_EQ(b.back(), 2);
}

TEST(QueueAssignment, SelfAssignment) {
  TQueueOnMass<int> q(5);
  q.push(42);
  q.push(43);

  q = q;

  EXPECT_EQ(q.size(), static_cast<size_t>(2));
  EXPECT_EQ(q.front(), 42);
  EXPECT_EQ(q.back(), 43);
  EXPECT_FALSE(q.is_empty());
}

TEST(QueueAssignment, AssignEmptyToNonEmpty) {
  TQueueOnMass<int> a(5);

  TQueueOnMass<int> b(3);
  b.push(1);
  b.push(2);

  b = a;
  EXPECT_TRUE(b.is_empty());
  EXPECT_EQ(b.size(), static_cast<size_t>(0));
  EXPECT_EQ(b.capacity(), static_cast<size_t>(5));
}

TEST(QueueAssignment, AssignWrappedQueue) {
  TQueueOnMass<int> a(3);
  a.push(1);
  a.push(2);
  a.push(3);
  a.pop();
  a.pop();
  a.push(4);
  a.push(5);

  TQueueOnMass<int> b(2);
  b.push(10);

  b = a;

  EXPECT_EQ(b.capacity(), static_cast<size_t>(3));
  EXPECT_TRUE(b.is_full());
  EXPECT_EQ(b.pop(), 3);
  EXPECT_EQ(b.pop(), 4);
  EXPECT_EQ(b.pop(), 5);
  EXPECT_TRUE(b.is_empty());
}

TEST(QueueAssignment, AssignChain) {
  TQueueOnMass<int> a(5);
  a.push(10);
  a.push(20);

  TQueueOnMass<int> b(3);
  TQueueOnMass<int> c(7);

  c = b = a;

  EXPECT_EQ(b.front(), 10);
  EXPECT_EQ(b.back(), 20);
  EXPECT_EQ(c.front(), 10);
  EXPECT_EQ(c.back(), 20);
}

// ============================================================
//  push
// ============================================================

TEST(QueuePush, SingleElement) {
  TQueueOnMass<int> q(5);
  ASSERT_NO_THROW(q.push(42));
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(1));
}

TEST(QueuePush, MultipleElements) {
  TQueueOnMass<int> q(5);
  for (int i = 0; i < 5; ++i) {
    ASSERT_NO_THROW(q.push(i));
  }
  EXPECT_TRUE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(5));
}

TEST(QueuePush, OverflowThrows) {
  TQueueOnMass<int> q(2);
  q.push(1);
  q.push(2);
  ASSERT_THROW(q.push(3), std::overflow_error);
}

TEST(QueuePush, OverflowOnCapacityOne) {
  TQueueOnMass<int> q(1);
  q.push(1);
  ASSERT_THROW(q.push(2), std::overflow_error);
}

// ============================================================
//  pop
// ============================================================

TEST(QueuePop, ReturnsFirstPushed) {
  TQueueOnMass<int> q(5);
  q.push(10);
  q.push(20);

  EXPECT_EQ(q.pop(), 10);
}

TEST(QueuePop, FIFOOrder) {
  TQueueOnMass<int> q(5);
  q.push(1);
  q.push(2);
  q.push(3);

  EXPECT_EQ(q.pop(), 1);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 3);
}

TEST(QueuePop, EmptyAfterPoppingAll) {
  TQueueOnMass<int> q(3);
  q.push(1);
  q.push(2);
  q.pop();
  q.pop();

  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
}

TEST(QueuePop, EmptyQueueThrows) {
  TQueueOnMass<int> q(5);
  ASSERT_THROW(q.pop(), std::underflow_error);
}

// ============================================================
//  Кольцевой буфер
// ============================================================

TEST(QueueCircularBuffer, WrapAroundAfterPartialPop) {
  TQueueOnMass<int> q(3);
  q.push(1);
  q.push(2);
  q.push(3);

  EXPECT_EQ(q.pop(), 1);
  EXPECT_FALSE(q.is_full());

  ASSERT_NO_THROW(q.push(4));
  EXPECT_TRUE(q.is_full());
  EXPECT_EQ(q.front(), 2);
  EXPECT_EQ(q.back(), 4);

  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 3);
  EXPECT_EQ(q.pop(), 4);
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueCircularBuffer, MultipleWrapAroundCycles) {
  TQueueOnMass<int> q(3);
  int next_push = 0;
  int next_pop = 0;

  q.push(next_push++);
  q.push(next_push++);

  for (int i = 0; i < 20; ++i) {
    ASSERT_NO_THROW(q.push(next_push++));
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.size(), static_cast<size_t>(3));
    EXPECT_EQ(q.pop(), next_pop++);
    EXPECT_EQ(q.size(), static_cast<size_t>(2));
  }

  EXPECT_EQ(q.pop(), next_pop++);
  EXPECT_EQ(q.pop(), next_pop++);
  EXPECT_TRUE(q.is_empty());
}

// ============================================================
//  front / back (мутабельные и const-версии)
// ============================================================

TEST(QueueFrontBack, ReturnCorrectElements) {
  TQueueOnMass<int> q(5);
  q.push(10);
  q.push(20);
  q.push(30);

  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 30);
}

TEST(QueueFrontBack, DoNotRemoveElements) {
  TQueueOnMass<int> q(5);
  q.push(42);

  q.front();
  q.back();

  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(1));
  EXPECT_EQ(q.front(), 42);
  EXPECT_EQ(q.back(), 42);
}

TEST(QueueFrontBack, EmptyQueueThrows) {
  TQueueOnMass<int> q(5);
  ASSERT_THROW(q.front(), std::underflow_error);
  ASSERT_THROW(q.back(), std::underflow_error);
}

TEST(QueueFrontBack, MutableAccessAllowsModification) {
  TQueueOnMass<int> q(5);
  q.push(1);
  q.push(2);

  q.front() = 100;
  q.back() = 200;

  EXPECT_EQ(q.pop(), 100);
  EXPECT_EQ(q.pop(), 200);
}

TEST(QueueFrontBack, BackWhenTailWrappedToZero) {
  TQueueOnMass<int> q(3);
  q.push(1);
  q.push(2);
  q.push(3);  // _tail == 0

  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.front(), 1);
}

TEST(QueueConstFrontBack, ReturnCorrectValues) {
  TQueueOnMass<int> q(5);
  q.push(7);
  q.push(14);

  const TQueueOnMass<int>& cq = q;
  EXPECT_EQ(cq.front(), 7);
  EXPECT_EQ(cq.back(), 14);
}

TEST(QueueConstFrontBack, EmptyQueueThrows) {
  TQueueOnMass<int> q(5);
  const TQueueOnMass<int>& cq = q;
  ASSERT_THROW(cq.front(), std::underflow_error);
  ASSERT_THROW(cq.back(), std::underflow_error);
}

// ============================================================
//  is_empty / is_full / size / capacity
// ============================================================

TEST(QueueState, EmptyAndFullTransitions) {
  TQueueOnMass<int> q(2);
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
  EXPECT_EQ(q.capacity(), static_cast<size_t>(2));

  q.push(1);
  EXPECT_FALSE(q.is_empty());
  EXPECT_FALSE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(1));

  q.push(2);
  EXPECT_FALSE(q.is_empty());
  EXPECT_TRUE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(2));

  q.pop();
  EXPECT_FALSE(q.is_empty());
  EXPECT_FALSE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(1));

  q.pop();
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
}

TEST(QueueState, CapacityOneTransitions) {
  TQueueOnMass<int> q(1);
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());

  q.push(99);
  EXPECT_FALSE(q.is_empty());
  EXPECT_TRUE(q.is_full());
  EXPECT_EQ(q.front(), 99);
  EXPECT_EQ(q.back(), 99);

  EXPECT_EQ(q.pop(), 99);
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());
}

// ============================================================
//  Работа с разными типами
// ============================================================

TEST(QueueTypes, WorksWithChar) {
  TQueueOnMass<char> q(3);
  q.push('a');
  q.push('b');

  EXPECT_EQ(q.front(), 'a');
  EXPECT_EQ(q.back(), 'b');
  EXPECT_EQ(q.pop(), 'a');
  EXPECT_EQ(q.pop(), 'b');
}

TEST(QueueTypes, WorksWithDouble) {
  TQueueOnMass<double> q(3);
  q.push(3.14);
  q.push(2.71);

  EXPECT_DOUBLE_EQ(q.pop(), 3.14);
  EXPECT_DOUBLE_EQ(q.pop(), 2.71);
}

TEST(QueueTypes, WorksWithString) {
  TQueueOnMass<std::string> q(3);
  q.push("hello");
  q.push("world");

  EXPECT_EQ(q.front(), "hello");
  EXPECT_EQ(q.back(), "world");
  EXPECT_EQ(q.pop(), "hello");
  EXPECT_EQ(q.pop(), "world");
}
