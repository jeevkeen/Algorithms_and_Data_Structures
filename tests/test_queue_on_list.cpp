// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "../QueueOnListLib/QueueOnList.hpp"

using QueueOnList::Queue;
using QueueOnList::TQueueOnList;

namespace {

struct QueueLifetimeTracker {
  static int live_count;
  int value;

  QueueLifetimeTracker() : value(0) {
    ++live_count;
  }

  explicit QueueLifetimeTracker(int v) : value(v) {
    ++live_count;
  }

  QueueLifetimeTracker(const QueueLifetimeTracker& other)
      : value(other.value) {
    ++live_count;
  }

  QueueLifetimeTracker(QueueLifetimeTracker&& other) noexcept
      : value(other.value) {
    ++live_count;
  }

  QueueLifetimeTracker& operator=(const QueueLifetimeTracker& other) {
    value = other.value;
    return *this;
  }

  QueueLifetimeTracker& operator=(QueueLifetimeTracker&& other) noexcept {
    value = other.value;
    return *this;
  }

  ~QueueLifetimeTracker() {
    --live_count;
  }

  bool operator==(const QueueLifetimeTracker& other) const {
    return value == other.value;
  }
};

int QueueLifetimeTracker::live_count = 0;

}  // namespace

// ============================================================
//  Конструкторы и пустая очередь
// ============================================================

TEST(QueueOnListConstructor, DefaultIsEmptyAndThrows) {
  TQueueOnList<int> q;
  const TQueueOnList<int>& cq = q;

  EXPECT_TRUE(q.is_empty());
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
  ASSERT_THROW(q.pop(), std::underflow_error);
  ASSERT_THROW(q.front(), std::underflow_error);
  ASSERT_THROW(q.back(), std::underflow_error);
  ASSERT_THROW(cq.front(), std::underflow_error);
  ASSERT_THROW(cq.back(), std::underflow_error);
}

TEST(QueueOnListConstructor, InitializerListPreservesFIFO) {
  TQueueOnList<int> q{1, 2, 3};
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(3));
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.pop(), 1);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 3);
  EXPECT_TRUE(q.is_empty());

  Queue<int> empty{};
  EXPECT_TRUE(empty.empty());
  EXPECT_EQ(empty.size(), static_cast<size_t>(0));
}

// ============================================================
//  push / pop / front / back / FIFO
// ============================================================

TEST(QueueOnListOps, SingleElementTransitionAndReuse) {
  TQueueOnList<int> q;
  q.push(10);
  EXPECT_EQ(q.size(), static_cast<size_t>(1));
  EXPECT_EQ(&q.front(), &q.back());
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 10);

  EXPECT_EQ(q.pop(), 10);
  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), static_cast<size_t>(0));
  ASSERT_THROW(q.front(), std::underflow_error);
  ASSERT_THROW(q.back(), std::underflow_error);
  ASSERT_THROW(q.pop(), std::underflow_error);

  // Повторная вставка после опустошения проверяет сброс хвоста _tail.
  q.push(20);
  EXPECT_EQ(q.size(), static_cast<size_t>(1));
  EXPECT_EQ(q.front(), 20);
  EXPECT_EQ(q.back(), 20);
  EXPECT_EQ(&q.front(), &q.back());

  q.push(30);
  EXPECT_EQ(q.front(), 20);
  EXPECT_EQ(q.back(), 30);
  EXPECT_EQ(q.pop(), 20);
  EXPECT_EQ(q.pop(), 30);
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnListOps, StrictFIFOInterleavedWithRefills) {
  TQueueOnList<int> q;
  int next_push = 0;
  int next_pop = 0;

  for (int cycle = 0; cycle < 5; ++cycle) {
    for (int i = 0; i < 10; ++i) {
      q.push(next_push++);
      if (i % 2 == 1) {
        EXPECT_EQ(q.front(), next_pop);
        EXPECT_EQ(q.pop(), next_pop++);
      }
    }
    while (!q.is_empty()) {
      EXPECT_EQ(q.front(), next_pop);
      EXPECT_EQ(q.pop(), next_pop++);
    }
    EXPECT_EQ(q.size(), static_cast<size_t>(0));
  }
  EXPECT_EQ(next_push, next_pop);
}

TEST(QueueOnListOps, FrontAndBackMutableAndConst) {
  TQueueOnList<int> q;
  q.push(1);
  q.push(2);
  q.push(3);

  q.front() = 100;
  q.back() = 300;
  const TQueueOnList<int>& cq = q;
  EXPECT_EQ(cq.front(), 100);
  EXPECT_EQ(cq.back(), 300);
  EXPECT_EQ(cq.size(), static_cast<size_t>(3));

  EXPECT_EQ(q.pop(), 100);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 300);
}

TEST(QueueOnListOps, DynamicGrowthLargeCount) {
  const int count = 10000;
  TQueueOnList<int> q;
  for (int i = 0; i < count; ++i) {
    q.push(i);
  }
  EXPECT_EQ(q.size(), static_cast<size_t>(count));
  EXPECT_EQ(q.front(), 0);
  EXPECT_EQ(q.back(), count - 1);

  for (int i = 0; i < count; ++i) {
    EXPECT_EQ(q.pop(), i);
  }
  EXPECT_TRUE(q.is_empty());
}

// ============================================================
//  Копирование, перемещение, swap, clear, сравнение
// ============================================================

TEST(QueueOnListCopyMove, CopyIsDeepAndTailIndependent) {
  TQueueOnList<int> a{1, 2, 3};
  TQueueOnList<int> copy(a);
  EXPECT_TRUE(copy == a);
  EXPECT_FALSE(copy != a);

  copy.push(4);
  copy.front() = 10;
  EXPECT_EQ(a.size(), static_cast<size_t>(3));
  EXPECT_EQ(a.front(), 1);
  EXPECT_EQ(a.back(), 3);
  EXPECT_EQ(copy.size(), static_cast<size_t>(4));
  EXPECT_EQ(copy.front(), 10);
  EXPECT_EQ(copy.back(), 4);
  EXPECT_TRUE(copy != a);
}

TEST(QueueOnListCopyMove, AssignmentSelfEmptyAndChain) {
  TQueueOnList<int> a{10, 20};
  TQueueOnList<int> b{99};
  TQueueOnList<int> c;

  c = b = a;
  EXPECT_TRUE(b == a);
  EXPECT_TRUE(c == a);

  b.push(30);
  EXPECT_EQ(a.back(), 20);
  EXPECT_EQ(b.back(), 30);
  EXPECT_EQ(c.back(), 20);

  b = b;  // Самоприсваивание.
  EXPECT_EQ(b.size(), static_cast<size_t>(3));
  EXPECT_EQ(b.front(), 10);
  EXPECT_EQ(b.back(), 30);

  TQueueOnList<int> empty;
  b = empty;
  EXPECT_TRUE(b.is_empty());
  EXPECT_TRUE(b == empty);
}

TEST(QueueOnListCopyMove, MoveSwapAndClear) {
  TQueueOnList<int> source{1, 2, 3};
  TQueueOnList<int> moved(std::move(source));
  EXPECT_EQ(moved.size(), static_cast<size_t>(3));
  EXPECT_EQ(moved.front(), 1);
  EXPECT_EQ(moved.back(), 3);
  EXPECT_TRUE(source.is_empty());

  source.push(5);
  EXPECT_EQ(source.front(), 5);
  EXPECT_EQ(source.back(), 5);

  TQueueOnList<int> target{100};
  target = std::move(moved);
  EXPECT_EQ(target.size(), static_cast<size_t>(3));
  EXPECT_EQ(target.front(), 1);
  EXPECT_EQ(target.back(), 3);
  EXPECT_TRUE(moved.is_empty());

  target.swap(source);
  EXPECT_EQ(target.front(), 5);
  EXPECT_EQ(target.back(), 5);
  EXPECT_EQ(source.front(), 1);
  EXPECT_EQ(source.back(), 3);

  source.clear();
  EXPECT_TRUE(source.is_empty());
  EXPECT_EQ(source.size(), static_cast<size_t>(0));
  ASSERT_THROW(source.pop(), std::underflow_error);
}

// ============================================================
//  Время жизни объектов и разные типы
// ============================================================

TEST(QueueOnListLifetime, NoLeaksAcrossOperations) {
  QueueLifetimeTracker::live_count = 0;
  {
    TQueueOnList<QueueLifetimeTracker> q;
    q.push(QueueLifetimeTracker(1));
    q.push(QueueLifetimeTracker(2));
    q.push(QueueLifetimeTracker(3));
    EXPECT_EQ(QueueLifetimeTracker::live_count, 3);

    TQueueOnList<QueueLifetimeTracker> copy(q);
    EXPECT_EQ(QueueLifetimeTracker::live_count, 6);

    TQueueOnList<QueueLifetimeTracker> moved(std::move(copy));
    EXPECT_EQ(QueueLifetimeTracker::live_count, 6);
    EXPECT_TRUE(copy.is_empty());

    moved.pop();
    EXPECT_EQ(QueueLifetimeTracker::live_count, 5);

    q.clear();
    EXPECT_EQ(QueueLifetimeTracker::live_count, 2);
  }
  EXPECT_EQ(QueueLifetimeTracker::live_count, 0);
}

TEST(QueueOnListTypes, WorksWithCharDoubleAndString) {
  TQueueOnList<char> cq;
  cq.push('a');
  cq.push('b');
  EXPECT_EQ(cq.front(), 'a');
  EXPECT_EQ(cq.back(), 'b');
  EXPECT_EQ(cq.pop(), 'a');
  EXPECT_EQ(cq.pop(), 'b');

  TQueueOnList<double> dq;
  dq.push(3.14);
  dq.push(2.71);
  EXPECT_DOUBLE_EQ(dq.pop(), 3.14);
  EXPECT_DOUBLE_EQ(dq.pop(), 2.71);

  TQueueOnList<std::string> sq;
  sq.push("hello");
  sq.push("world");
  EXPECT_EQ(sq.front(), "hello");
  EXPECT_EQ(sq.back(), "world");
  EXPECT_EQ(sq.pop(), "hello");
  EXPECT_EQ(sq.pop(), "world");
}
