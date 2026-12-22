// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../DoubleLinkedListLib/DoubleLinkedList.hpp"

namespace {

template <class T>
void ExpectDoubleListEquals(const DoubleLinkedList<T>& list,
                            const std::vector<T>& expected) {
  EXPECT_EQ(list.is_empty(), expected.empty());
  ASSERT_EQ(list.size(), expected.size());
  if (!expected.empty()) {
    EXPECT_EQ(list.front(), expected.front());
    EXPECT_EQ(list.back(), expected.back());
  }

  // Прямой проход.
  size_t i = 0;
  for (const T& val : list) {
    EXPECT_EQ(val, expected[i]);
    EXPECT_EQ(list[i], expected[i]);
    ++i;
  }
  EXPECT_EQ(i, expected.size());

  // Обратный проход от end().
  std::vector<T> reversed;
  typename DoubleLinkedList<T>::const_iterator it = list.end();
  while (it != list.begin()) {
    --it;
    reversed.push_back(*it);
  }
  ASSERT_EQ(reversed.size(), expected.size());
  for (size_t k = 0; k < expected.size(); ++k) {
    EXPECT_EQ(reversed[k], expected[expected.size() - 1 - k]);
  }
}

struct DLLLifetimeTracker {
  static int live_count;
  int value;

  DLLLifetimeTracker() : value(0) { ++live_count; }
  explicit DLLLifetimeTracker(int v) : value(v) { ++live_count; }
  DLLLifetimeTracker(const DLLLifetimeTracker& other) : value(other.value) {
    ++live_count;
  }
  DLLLifetimeTracker(DLLLifetimeTracker&& other) noexcept
      : value(other.value) {
    ++live_count;
  }
  DLLLifetimeTracker& operator=(const DLLLifetimeTracker& other) {
    value = other.value;
    return *this;
  }
  DLLLifetimeTracker& operator=(DLLLifetimeTracker&& other) noexcept {
    value = other.value;
    return *this;
  }
  ~DLLLifetimeTracker() { --live_count; }
  bool operator==(const DLLLifetimeTracker& other) const {
    return value == other.value;
  }
};

int DLLLifetimeTracker::live_count = 0;

}  // namespace

TEST(DoubleListConstructor, DefaultAndInitializerList) {
  DoubleLinkedList<int> empty;
  ExpectDoubleListEquals(empty, {});

  DoubleLinkedList<int> single{42};
  ExpectDoubleListEquals(single, {42});

  DoubleLinkedList<int> multi{10, 20, 30, 40};
  ExpectDoubleListEquals(multi, {10, 20, 30, 40});
}

TEST(DoubleListPushPop, PushPopAndReuse) {
  DoubleLinkedList<int> list;
  ASSERT_THROW(list.pop_front(), std::underflow_error);
  ASSERT_THROW(list.pop_back(), std::underflow_error);

  list.push_front(2);
  list.push_back(3);
  list.push_front(1);
  ExpectDoubleListEquals(list, {1, 2, 3});

  EXPECT_EQ(list.pop_front(), 1);
  ExpectDoubleListEquals(list, {2, 3});
  EXPECT_EQ(list.pop_back(), 3);
  ExpectDoubleListEquals(list, {2});
  EXPECT_EQ(list.pop_back(), 2);
  ExpectDoubleListEquals(list, {});

  list.push_back(99);
  ExpectDoubleListEquals(list, {99});
  EXPECT_EQ(list.pop_front(), 99);
  ExpectDoubleListEquals(list, {});
}

TEST(DoubleListIndexedOps, InsertAndErase) {
  DoubleLinkedList<int> list;
  list.insert(0, 30);
  list.insert(0, 10);
  list.insert(2, 50);
  list.insert(1, 20);
  list.insert(3, 40);
  ExpectDoubleListEquals(list, {10, 20, 30, 40, 50});
  ASSERT_THROW(list.insert(6, 60), std::out_of_range);
  ASSERT_THROW(list.erase(5), std::out_of_range);

  EXPECT_EQ(list.erase(2), 30);
  ExpectDoubleListEquals(list, {10, 20, 40, 50});
  EXPECT_EQ(list.erase(3), 50);
  ExpectDoubleListEquals(list, {10, 20, 40});
  EXPECT_EQ(list.erase(0), 10);
  ExpectDoubleListEquals(list, {20, 40});
  EXPECT_EQ(list.erase(1), 40);
  ExpectDoubleListEquals(list, {20});
  EXPECT_EQ(list.erase(0), 20);
  ExpectDoubleListEquals(list, {});
}

TEST(DoubleListAccess, FrontBackAndSubscript) {
  DoubleLinkedList<int> empty;
  const DoubleLinkedList<int>& cempty = empty;
  ASSERT_THROW(empty.front(), std::underflow_error);
  ASSERT_THROW(empty.back(), std::underflow_error);
  ASSERT_THROW(cempty.front(), std::underflow_error);
  ASSERT_THROW(cempty.back(), std::underflow_error);
  ASSERT_THROW(empty[0], std::out_of_range);
  ASSERT_THROW(cempty[0], std::out_of_range);

  DoubleLinkedList<int> list{1, 2, 3};
  list.front() = 10;
  list[1] = 20;
  list.back() = 30;
  ExpectDoubleListEquals(list, {10, 20, 30});
}

TEST(DoubleListCopyMove, CopyMoveSwapAndLifetime) {
  DoubleLinkedList<int> a{1, 2, 3};
  DoubleLinkedList<int> copy(a);
  EXPECT_TRUE(copy == a);
  copy.push_back(4);
  copy.front() = 99;
  ExpectDoubleListEquals(a, {1, 2, 3});
  ExpectDoubleListEquals(copy, {99, 2, 3, 4});
  EXPECT_TRUE(copy != a);

  DoubleLinkedList<int> assigned{7};
  assigned = a;
  ExpectDoubleListEquals(assigned, {1, 2, 3});
  assigned = assigned;
  ExpectDoubleListEquals(assigned, {1, 2, 3});

  DoubleLinkedList<int> moved(std::move(assigned));
  ExpectDoubleListEquals(moved, {1, 2, 3});
  ExpectDoubleListEquals(assigned, {});

  assigned = std::move(copy);
  ExpectDoubleListEquals(assigned, {99, 2, 3, 4});
  ExpectDoubleListEquals(copy, {});

  a.swap(assigned);
  ExpectDoubleListEquals(a, {99, 2, 3, 4});
  ExpectDoubleListEquals(assigned, {1, 2, 3});

  DLLLifetimeTracker::live_count = 0;
  {
    DoubleLinkedList<DLLLifetimeTracker> tracked;
    tracked.push_back(DLLLifetimeTracker(1));
    tracked.push_front(DLLLifetimeTracker(0));
    tracked.insert(1, DLLLifetimeTracker(2));
    EXPECT_EQ(DLLLifetimeTracker::live_count, 3);

    DoubleLinkedList<DLLLifetimeTracker> tc(tracked);
    EXPECT_EQ(DLLLifetimeTracker::live_count, 6);
    tc.pop_back();
    tc.pop_front();
    EXPECT_EQ(DLLLifetimeTracker::live_count, 4);
    tracked.clear();
    EXPECT_EQ(DLLLifetimeTracker::live_count, 1);
  }
  EXPECT_EQ(DLLLifetimeTracker::live_count, 0);
}

TEST(DoubleListIterators, DereferenceModifyAndErrors) {
  DoubleLinkedList<int> list{10, 20, 30};
  DoubleLinkedList<int>::iterator it = list.begin();
  *it = 11;
  *(it + 1) += 2;
  *(list.end() - 1) = 33;
  ExpectDoubleListEquals(list, {11, 22, 33});

  struct Item {
    int id;
    std::string label;
  };
  DoubleLinkedList<Item> items{{1, "a"}, {2, "b"}};
  items.begin()->id = 100;
  (items.end() - 1)->label = "beta";
  EXPECT_EQ(items.front().id, 100);
  EXPECT_EQ(items.back().label, "beta");

  DoubleLinkedList<int>::iterator default_it;
  EXPECT_THROW(*default_it, std::out_of_range);
  EXPECT_THROW(*list.end(), std::out_of_range);
  EXPECT_THROW((void)items.end()->id, std::out_of_range);
}

TEST(DoubleListIterators, AssignmentEqualityIncrementDecrement) {
  DoubleLinkedList<int> empty;
  EXPECT_TRUE(empty.begin() == empty.end());
  EXPECT_FALSE(empty.begin() != empty.end());
  EXPECT_THROW(empty.end() - 1, std::out_of_range);

  DoubleLinkedList<int> dup{7, 7};
  DoubleLinkedList<int>::iterator it1 = dup.begin();
  DoubleLinkedList<int>::iterator it2;
  it2 = it1;
  EXPECT_TRUE(it1 == it2);
  it1 = it1;
  ++it2;
  EXPECT_EQ(*it1, *it2);
  EXPECT_TRUE(it1 != it2);

  DoubleLinkedList<int> list{1, 2, 3};
  DoubleLinkedList<int>::iterator it = list.begin();
  EXPECT_EQ(&++it, &it);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(*it++, 2);
  EXPECT_EQ(*it, 3);
  *it++ = 30;
  EXPECT_TRUE(it == list.end());

  DoubleLinkedList<int>::iterator& ref = --it;
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 30);
  EXPECT_EQ(*it--, 30);
  EXPECT_EQ(*it, 2);
  *it = 20;
  ExpectDoubleListEquals(list, {1, 20, 30});

  // Повторный -- за левой границей не должен зацикливаться на tail.
  --it;
  EXPECT_EQ(*it, 1);
  --it;
  EXPECT_TRUE(it == list.end());
  --it;
  EXPECT_TRUE(it == list.end());
}

TEST(DoubleListIterators, PlusPlusEqualsMinusMinusEquals) {
  DoubleLinkedList<int> list{10, 20, 30, 40, 50};
  DoubleLinkedList<int>::iterator it = list.begin();

  EXPECT_TRUE(it + 0 == it);
  EXPECT_TRUE(it - 0 == it);
  EXPECT_EQ(*(it + 3), 40);
  EXPECT_EQ(*it, 10);
  EXPECT_TRUE(it + 5 == list.end());
  EXPECT_THROW(it + 6, std::out_of_range);

  EXPECT_EQ(*(list.end() - 1), 50);
  EXPECT_TRUE(list.end() - 5 == list.begin());
  EXPECT_TRUE(list.end() - 6 == list.end());
  EXPECT_THROW(list.end() - 7, std::out_of_range);

  EXPECT_EQ(*(it += 2), 30);
  *it = 300;
  EXPECT_EQ(*(it -= 1), 20);
  *it = 200;
  EXPECT_EQ(*(it += -1), 10);
  EXPECT_EQ(*(it -= -3), 40);
  *it = 400;
  ExpectDoubleListEquals(list, {10, 200, 300, 400, 50});

  // Исключение не портит позицию итератора.
  it = list.begin() + 1;
  EXPECT_THROW(it -= 3, std::out_of_range);
  EXPECT_EQ(*it, 200);
  EXPECT_THROW(it += 5, std::out_of_range);
  EXPECT_EQ(*it, 200);

  const DoubleLinkedList<int>& clist = list;
  DoubleLinkedList<int>::const_iterator cit = clist.end();
  cit -= 2;
  EXPECT_EQ(*cit, 400);
  EXPECT_EQ(*(cit + 1), 50);
}
