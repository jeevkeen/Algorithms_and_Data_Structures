// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../ListLib/List.hpp"

namespace {

template <class T>
void ExpectListEquals(const List<T>& list, const std::vector<T>& expected) {
  EXPECT_EQ(list.is_empty(), expected.empty());
  ASSERT_EQ(list.size(), expected.size());
  if (!expected.empty()) {
    EXPECT_EQ(list.front(), expected.front());
    EXPECT_EQ(list.back(), expected.back());
  }

  size_t i = 0;
  for (const T& val : list) {
    EXPECT_EQ(val, expected[i]);
    EXPECT_EQ(list[i], expected[i]);
    ++i;
  }
  EXPECT_EQ(i, expected.size());
}

struct ListLifetimeTracker {
  static int live_count;
  int value;

  ListLifetimeTracker() : value(0) { ++live_count; }
  explicit ListLifetimeTracker(int v) : value(v) { ++live_count; }
  ListLifetimeTracker(const ListLifetimeTracker& other) : value(other.value) {
    ++live_count;
  }
  ListLifetimeTracker(ListLifetimeTracker&& other) noexcept
      : value(other.value) {
    ++live_count;
  }
  ListLifetimeTracker& operator=(const ListLifetimeTracker& other) {
    value = other.value;
    return *this;
  }
  ListLifetimeTracker& operator=(ListLifetimeTracker&& other) noexcept {
    value = other.value;
    return *this;
  }
  ~ListLifetimeTracker() { --live_count; }
  bool operator==(const ListLifetimeTracker& other) const {
    return value == other.value;
  }
};

int ListLifetimeTracker::live_count = 0;

}  // namespace

TEST(ListConstructor, DefaultAndInitializerList) {
  List<int> empty;
  ExpectListEquals(empty, {});

  List<int> single{42};
  ExpectListEquals(single, {42});

  List<int> multi{10, 20, 30, 40};
  ExpectListEquals(multi, {10, 20, 30, 40});
}

TEST(ListPushPop, PushFrontAndBackFromEmpty) {
  List<int> list;
  list.push_front(7);
  ExpectListEquals(list, {7});

  list.push_back(8);
  ExpectListEquals(list, {7, 8});

  list.push_front(6);
  ExpectListEquals(list, {6, 7, 8});
}

TEST(ListPushPop, PopFrontAndBackEdgeCases) {
  List<int> list;
  ASSERT_THROW(list.pop_front(), std::underflow_error);
  ASSERT_THROW(list.pop_back(), std::underflow_error);

  list.push_back(1);
  EXPECT_EQ(list.pop_front(), 1);
  ExpectListEquals(list, {});

  list.push_back(2);
  EXPECT_EQ(list.pop_back(), 2);
  ExpectListEquals(list, {});

  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  EXPECT_EQ(list.pop_back(), 30);
  ExpectListEquals(list, {10, 20});
  EXPECT_EQ(list.pop_front(), 10);
  ExpectListEquals(list, {20});
  EXPECT_EQ(list.pop_back(), 20);
  ExpectListEquals(list, {});

  // Проверка корректной переиспользуемости _tail после опустошения.
  list.push_back(99);
  ExpectListEquals(list, {99});
}

TEST(ListIndexedOps, InsertAndErase) {
  List<int> list;
  list.insert(0, 20);
  list.insert(0, 10);
  list.insert(2, 40);
  list.insert(2, 30);
  ExpectListEquals(list, {10, 20, 30, 40});
  ASSERT_THROW(list.insert(5, 50), std::out_of_range);

  ASSERT_THROW(list.erase(4), std::out_of_range);
  EXPECT_EQ(list.erase(0), 10);
  ExpectListEquals(list, {20, 30, 40});
  EXPECT_EQ(list.erase(2), 40);
  ExpectListEquals(list, {20, 30});
  EXPECT_EQ(list.erase(0), 20);
  ExpectListEquals(list, {30});
  EXPECT_EQ(list.erase(0), 30);
  ExpectListEquals(list, {});
  ASSERT_THROW(list.erase(0), std::out_of_range);
}

TEST(ListAccess, FrontBackAndSubscript) {
  List<int> empty;
  const List<int>& cempty = empty;
  ASSERT_THROW(empty.front(), std::underflow_error);
  ASSERT_THROW(empty.back(), std::underflow_error);
  ASSERT_THROW(cempty.front(), std::underflow_error);
  ASSERT_THROW(cempty.back(), std::underflow_error);
  ASSERT_THROW(empty[0], std::out_of_range);
  ASSERT_THROW(cempty[0], std::out_of_range);

  List<int> list{1, 2, 3};
  list.front() = 10;
  list[1] = 20;
  list.back() = 30;
  ExpectListEquals(list, {10, 20, 30});
  ASSERT_THROW(list[3], std::out_of_range);
}

TEST(ListCopyMove, CopyMoveSwapAndCompare) {
  List<int> a{1, 2, 3};
  List<int> copy(a);
  EXPECT_TRUE(copy == a);
  EXPECT_FALSE(copy != a);

  copy.push_back(4);
  copy.front() = 100;
  ExpectListEquals(a, {1, 2, 3});
  ExpectListEquals(copy, {100, 2, 3, 4});
  EXPECT_TRUE(copy != a);

  List<int> assigned{9};
  assigned = a;
  ExpectListEquals(assigned, {1, 2, 3});
  assigned = assigned;
  ExpectListEquals(assigned, {1, 2, 3});

  List<int> moved(std::move(assigned));
  ExpectListEquals(moved, {1, 2, 3});
  ExpectListEquals(assigned, {});

  assigned = std::move(copy);
  ExpectListEquals(assigned, {100, 2, 3, 4});
  ExpectListEquals(copy, {});

  a.swap(assigned);
  ExpectListEquals(a, {100, 2, 3, 4});
  ExpectListEquals(assigned, {1, 2, 3});
}

TEST(ListLifetime, NoLeaksAcrossOperations) {
  ListLifetimeTracker::live_count = 0;
  {
    List<ListLifetimeTracker> list;
    list.push_back(ListLifetimeTracker(1));
    list.push_front(ListLifetimeTracker(0));
    list.insert(1, ListLifetimeTracker(2));
    EXPECT_EQ(ListLifetimeTracker::live_count, 3);

    List<ListLifetimeTracker> copy(list);
    EXPECT_EQ(ListLifetimeTracker::live_count, 6);
    copy.pop_front();
    copy.pop_back();
    EXPECT_EQ(ListLifetimeTracker::live_count, 4);
    list.clear();
    EXPECT_EQ(ListLifetimeTracker::live_count, 1);
  }
  EXPECT_EQ(ListLifetimeTracker::live_count, 0);
}

TEST(ListIterators, DereferenceModifyAndErrors) {
  List<int> list{10, 20, 30};
  List<int>::iterator it = list.begin();
  *it = 11;
  *(it + 1) += 2;
  *(it + 2) = 33;
  ExpectListEquals(list, {11, 22, 33});

  struct Item {
    int id;
    std::string name;
  };
  List<Item> items{{1, "a"}, {2, "b"}};
  items.begin()->id = 100;
  (items.begin() + 1)->name = "beta";
  EXPECT_EQ(items.front().id, 100);
  EXPECT_EQ(items.back().name, "beta");

  List<int>::iterator default_it;
  EXPECT_THROW(*default_it, std::out_of_range);
  EXPECT_THROW(*list.end(), std::out_of_range);
  EXPECT_THROW((void)items.end()->id, std::out_of_range);
}

TEST(ListIterators, AssignmentEqualityAndIncrement) {
  List<int> empty;
  EXPECT_TRUE(empty.begin() == empty.end());
  EXPECT_FALSE(empty.begin() != empty.end());

  List<int> dup{5, 5};
  List<int>::iterator it1 = dup.begin();
  List<int>::iterator it2;
  it2 = it1;
  EXPECT_TRUE(it1 == it2);
  it1 = it1;
  EXPECT_TRUE(it1 == dup.begin());

  ++it2;
  EXPECT_EQ(*it1, *it2);
  EXPECT_TRUE(it1 != it2);

  List<int> list{1, 2, 3};
  List<int>::iterator it = list.begin();
  List<int>::iterator& ref = ++it;
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 2);

  List<int>::iterator old = it++;
  EXPECT_EQ(*old, 2);
  EXPECT_EQ(*it, 3);
  *old = 20;
  *it++ = 30;
  EXPECT_TRUE(it == list.end());
  ExpectListEquals(list, {1, 20, 30});

  ++it;
  EXPECT_TRUE(it == list.end());
}

TEST(ListIterators, PlusAndPlusEquals) {
  List<int> list{10, 20, 30, 40};
  List<int>::iterator it = list.begin();

  EXPECT_TRUE(it + 0 == it);
  EXPECT_EQ(*(it + 2), 30);
  EXPECT_EQ(*it, 10);
  EXPECT_TRUE(it + 4 == list.end());
  EXPECT_THROW(it + 5, std::out_of_range);
  EXPECT_THROW(it + (-1), std::out_of_range);

  List<int>::iterator& ref = (it += 2);
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 30);
  *it = 300;
  EXPECT_THROW(it += 3, std::out_of_range);
  EXPECT_EQ(*it, 300);  // Позиция не испорчена после исключения.
  EXPECT_THROW(it += -1, std::out_of_range);
  ExpectListEquals(list, {10, 20, 300, 40});

  const List<int>& clist = list;
  List<int>::const_iterator cit = clist.begin();
  EXPECT_EQ(*(cit + 2), 300);
  cit += 3;
  EXPECT_EQ(*cit, 40);
  EXPECT_TRUE(++cit == clist.end());
}
