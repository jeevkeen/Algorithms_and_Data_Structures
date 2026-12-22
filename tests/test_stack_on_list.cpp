// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../StackOnListLib/StackOnList.hpp"

using StackOnList::Stack;
using StackOnList::TStackOnList;

namespace {

struct StackLifetimeTracker {
  static int live_count;
  int value;

  StackLifetimeTracker() : value(0) {
    ++live_count;
  }

  explicit StackLifetimeTracker(int v) : value(v) {
    ++live_count;
  }

  StackLifetimeTracker(const StackLifetimeTracker& other)
      : value(other.value) {
    ++live_count;
  }

  StackLifetimeTracker(StackLifetimeTracker&& other) noexcept
      : value(other.value) {
    ++live_count;
  }

  StackLifetimeTracker& operator=(const StackLifetimeTracker& other) {
    value = other.value;
    return *this;
  }

  StackLifetimeTracker& operator=(StackLifetimeTracker&& other) noexcept {
    value = other.value;
    return *this;
  }

  ~StackLifetimeTracker() {
    --live_count;
  }

  bool operator==(const StackLifetimeTracker& other) const {
    return value == other.value;
  }
};

int StackLifetimeTracker::live_count = 0;

}  // namespace

// ============================================================
//  Конструкторы и пустой стек
// ============================================================

TEST(StackOnListConstructor, DefaultIsEmptyAndThrows) {
  TStackOnList<int> s;
  const TStackOnList<int>& cs = s;

  EXPECT_TRUE(s.is_empty());
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), static_cast<size_t>(0));
  ASSERT_THROW(s.pop(), std::underflow_error);
  ASSERT_THROW(s.top(), std::underflow_error);
  ASSERT_THROW(cs.top(), std::underflow_error);
}

TEST(StackOnListConstructor, InitializerListPushesInOrder) {
  TStackOnList<int> s{1, 2, 3};
  EXPECT_FALSE(s.is_empty());
  EXPECT_EQ(s.size(), static_cast<size_t>(3));
  EXPECT_EQ(s.top(), 3);
  EXPECT_EQ(s.pop(), 3);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());

  Stack<int> empty{};
  EXPECT_TRUE(empty.empty());
  EXPECT_EQ(empty.size(), static_cast<size_t>(0));
}

// ============================================================
//  push / pop / top / LIFO
// ============================================================

TEST(StackOnListOps, StrictLIFOWithReferenceModel) {
  TStackOnList<int> s;
  std::vector<int> model;

  for (int step = 0; step < 200; ++step) {
    if (step % 3 == 0 && !model.empty()) {
      EXPECT_EQ(s.top(), model.back());
      EXPECT_EQ(s.pop(), model.back());
      model.pop_back();
    } else {
      s.push(step);
      model.push_back(step);
    }
    EXPECT_EQ(s.size(), model.size());
    EXPECT_EQ(s.is_empty(), model.empty());
    if (!model.empty()) {
      EXPECT_EQ(s.top(), model.back());
    }
  }

  while (!model.empty()) {
    EXPECT_EQ(s.pop(), model.back());
    model.pop_back();
  }
  EXPECT_TRUE(s.is_empty());
  ASSERT_THROW(s.pop(), std::underflow_error);
}

TEST(StackOnListOps, TopMutableAndConstDoesNotRemove) {
  TStackOnList<int> s;
  s.push(10);
  s.push(20);

  s.top() = 200;
  const TStackOnList<int>& cs = s;
  EXPECT_EQ(cs.top(), 200);
  EXPECT_EQ(cs.size(), static_cast<size_t>(2));
  EXPECT_EQ(s.pop(), 200);
  EXPECT_EQ(s.pop(), 10);
}

TEST(StackOnListOps, TransitionsClearAndReuse) {
  TStackOnList<int> s;
  s.push(1);
  EXPECT_EQ(s.size(), static_cast<size_t>(1));
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());
  ASSERT_THROW(s.top(), std::underflow_error);

  for (int i = 0; i < 10; ++i) {
    s.push(i);
  }
  s.clear();
  EXPECT_TRUE(s.is_empty());
  EXPECT_EQ(s.size(), static_cast<size_t>(0));
  ASSERT_THROW(s.pop(), std::underflow_error);

  s.push(42);
  EXPECT_EQ(s.size(), static_cast<size_t>(1));
  EXPECT_EQ(s.top(), 42);
}

TEST(StackOnListOps, DynamicGrowthLargeCount) {
  const int count = 10000;
  TStackOnList<int> s;
  for (int i = 0; i < count; ++i) {
    s.push(i);
  }
  EXPECT_EQ(s.size(), static_cast<size_t>(count));
  EXPECT_EQ(s.top(), count - 1);

  for (int i = count - 1; i >= 0; --i) {
    EXPECT_EQ(s.pop(), i);
  }
  EXPECT_TRUE(s.is_empty());
}

// ============================================================
//  Копирование, перемещение, swap, сравнение
// ============================================================

TEST(StackOnListCopyMove, CopyIsDeepAndIndependent) {
  TStackOnList<int> a{1, 2, 3};
  TStackOnList<int> copy(a);
  EXPECT_TRUE(copy == a);
  EXPECT_FALSE(copy != a);

  copy.push(4);
  copy.top() = 40;
  EXPECT_EQ(a.size(), static_cast<size_t>(3));
  EXPECT_EQ(a.top(), 3);
  EXPECT_EQ(copy.size(), static_cast<size_t>(4));
  EXPECT_EQ(copy.top(), 40);
  EXPECT_TRUE(copy != a);
}

TEST(StackOnListCopyMove, AssignmentSelfEmptyAndChain) {
  TStackOnList<int> a{10, 20};
  TStackOnList<int> b{99};
  TStackOnList<int> c;

  c = b = a;
  EXPECT_TRUE(b == a);
  EXPECT_TRUE(c == a);

  b.push(30);
  EXPECT_EQ(a.top(), 20);
  EXPECT_EQ(b.top(), 30);
  EXPECT_EQ(c.top(), 20);

  b = b;  // Самоприсваивание.
  EXPECT_EQ(b.size(), static_cast<size_t>(3));
  EXPECT_EQ(b.top(), 30);

  TStackOnList<int> empty;
  b = empty;
  EXPECT_TRUE(b.is_empty());
  EXPECT_TRUE(b == empty);
}

TEST(StackOnListCopyMove, MoveAndSwap) {
  TStackOnList<int> source{1, 2, 3};
  TStackOnList<int> moved(std::move(source));
  EXPECT_EQ(moved.size(), static_cast<size_t>(3));
  EXPECT_EQ(moved.top(), 3);
  EXPECT_TRUE(source.is_empty());

  source.push(5);
  EXPECT_EQ(source.top(), 5);

  TStackOnList<int> target{100};
  target = std::move(moved);
  EXPECT_EQ(target.size(), static_cast<size_t>(3));
  EXPECT_EQ(target.top(), 3);
  EXPECT_TRUE(moved.is_empty());

  target.swap(source);
  EXPECT_EQ(target.size(), static_cast<size_t>(1));
  EXPECT_EQ(target.top(), 5);
  EXPECT_EQ(source.size(), static_cast<size_t>(3));
  EXPECT_EQ(source.top(), 3);
}

// ============================================================
//  Время жизни объектов и разные типы
// ============================================================

TEST(StackOnListLifetime, NoLeaksAcrossOperations) {
  StackLifetimeTracker::live_count = 0;
  {
    TStackOnList<StackLifetimeTracker> s;
    s.push(StackLifetimeTracker(1));
    s.push(StackLifetimeTracker(2));
    s.push(StackLifetimeTracker(3));
    EXPECT_EQ(StackLifetimeTracker::live_count, 3);

    TStackOnList<StackLifetimeTracker> copy(s);
    EXPECT_EQ(StackLifetimeTracker::live_count, 6);

    TStackOnList<StackLifetimeTracker> moved(std::move(copy));
    EXPECT_EQ(StackLifetimeTracker::live_count, 6);
    EXPECT_TRUE(copy.is_empty());

    moved.pop();
    EXPECT_EQ(StackLifetimeTracker::live_count, 5);

    s.clear();
    EXPECT_EQ(StackLifetimeTracker::live_count, 2);
  }
  EXPECT_EQ(StackLifetimeTracker::live_count, 0);
}

TEST(StackOnListTypes, WorksWithCharDoubleAndString) {
  TStackOnList<char> cs;
  cs.push('a');
  cs.push('b');
  EXPECT_EQ(cs.pop(), 'b');
  EXPECT_EQ(cs.pop(), 'a');

  TStackOnList<double> ds;
  ds.push(3.14);
  ds.push(2.71);
  EXPECT_DOUBLE_EQ(ds.pop(), 2.71);
  EXPECT_DOUBLE_EQ(ds.pop(), 3.14);

  TStackOnList<std::string> ss;
  ss.push("hello");
  ss.push("world");
  EXPECT_EQ(ss.top(), "world");
  EXPECT_EQ(ss.pop(), "world");
  EXPECT_EQ(ss.pop(), "hello");
}
