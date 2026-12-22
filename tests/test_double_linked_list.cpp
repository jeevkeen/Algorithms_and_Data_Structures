// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../DoubleLinkedListLib/DoubleLinkedList.hpp"

namespace {

template <class T>
void VerifyDoubleListInvariants(const DoubleLinkedList<T>& list) {
  const size_t n = list.size();
  EXPECT_EQ(list.is_empty(), n == 0);
  EXPECT_EQ(list.empty(), n == 0);

  if (n == 0) {
    EXPECT_EQ(list.head(), nullptr);
    EXPECT_EQ(list.tail(), nullptr);
    return;
  }

  ASSERT_NE(list.head(), nullptr);
  ASSERT_NE(list.tail(), nullptr);
  EXPECT_EQ(list.head()->prev, nullptr);
  EXPECT_EQ(list.tail()->next, nullptr);

  if (n == 1) {
    EXPECT_EQ(list.head(), list.tail());
    EXPECT_EQ(list.head()->next, nullptr);
    EXPECT_EQ(list.tail()->prev, nullptr);
    return;
  }

  // Прямой проход: проверка отсутствия циклов и согласованности next->prev.
  std::vector<const Node<T>*> forward_nodes;
  const Node<T>* current = list.head();
  size_t count = 0;
  while (current != nullptr && count <= n) {
    if (current->next != nullptr) {
      EXPECT_EQ(current->next->prev, current);
    }
    forward_nodes.push_back(current);
    current = current->next;
    ++count;
  }
  EXPECT_EQ(current, nullptr);
  EXPECT_EQ(count, n);
  EXPECT_EQ(forward_nodes.back(), list.tail());

  // Обратный проход: проверка отсутствия циклов и зеркальности forward_nodes.
  std::vector<const Node<T>*> backward_nodes;
  current = list.tail();
  count = 0;
  while (current != nullptr && count <= n) {
    if (current->prev != nullptr) {
      EXPECT_EQ(current->prev->next, current);
    }
    backward_nodes.push_back(current);
    current = current->prev;
    ++count;
  }
  EXPECT_EQ(current, nullptr);
  EXPECT_EQ(count, n);
  EXPECT_EQ(backward_nodes.back(), list.head());

  std::reverse(backward_nodes.begin(), backward_nodes.end());
  EXPECT_EQ(forward_nodes, backward_nodes);
}

template <class T>
void ExpectDoubleListEquals(const DoubleLinkedList<T>& list,
                            const std::vector<T>& expected) {
  VerifyDoubleListInvariants(list);
  ASSERT_EQ(list.size(), expected.size());
  if (!expected.empty()) {
    EXPECT_EQ(list.front(), expected.front());
    EXPECT_EQ(list.back(), expected.back());
  }

  const Node<T>* current = list.head();
  for (size_t i = 0; i < expected.size(); ++i) {
    ASSERT_NE(current, nullptr);
    EXPECT_EQ(current->data, expected[i]);
    EXPECT_EQ(list.at(i), expected[i]);
    EXPECT_EQ(list[i], expected[i]);
    current = current->next;
  }
  EXPECT_EQ(current, nullptr);
}

struct DLLLifetimeTracker {
  static int live_count;
  int value;

  DLLLifetimeTracker() : value(0) {
    ++live_count;
  }

  explicit DLLLifetimeTracker(int v) : value(v) {
    ++live_count;
  }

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

  ~DLLLifetimeTracker() {
    --live_count;
  }

  bool operator==(const DLLLifetimeTracker& other) const {
    return value == other.value;
  }
};

int DLLLifetimeTracker::live_count = 0;

}  // namespace

// ============================================================
//  Конструкторы
// ============================================================

TEST(DoubleListConstructor, DefaultIsEmpty) {
  DoubleLinkedList<int> list;
  ExpectDoubleListEquals(list, {});
}

TEST(DoubleListConstructor, InitializerList) {
  DoubleLinkedList<int> empty{};
  ExpectDoubleListEquals(empty, {});

  DoubleLinkedList<int> single{42};
  ExpectDoubleListEquals(single, {42});

  DoubleLinkedList<int> multi{10, 20, 30, 40};
  ExpectDoubleListEquals(multi, {10, 20, 30, 40});
}

// ============================================================
//  push_front / push_back / pop_front / pop_back
// ============================================================

TEST(DoubleListPushPop, PushFrontAndBackFromEmpty) {
  DoubleLinkedList<int> list;
  list.push_front(2);
  ExpectDoubleListEquals(list, {2});
  list.push_back(3);
  ExpectDoubleListEquals(list, {2, 3});
  list.push_front(1);
  ExpectDoubleListEquals(list, {1, 2, 3});
  list.push_back(4);
  ExpectDoubleListEquals(list, {1, 2, 3, 4});
}

TEST(DoubleListPushPop, PopFrontAllAndRefill) {
  DoubleLinkedList<int> list;
  ASSERT_THROW(list.pop_front(), std::underflow_error);

  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  EXPECT_EQ(list.pop_front(), 1);
  ExpectDoubleListEquals(list, {2, 3});
  EXPECT_EQ(list.pop_front(), 2);
  ExpectDoubleListEquals(list, {3});
  EXPECT_EQ(list.pop_front(), 3);
  ExpectDoubleListEquals(list, {});

  list.push_back(99);
  ExpectDoubleListEquals(list, {99});
}

TEST(DoubleListPushPop, PopBackAllAndRefill) {
  DoubleLinkedList<int> list;
  ASSERT_THROW(list.pop_back(), std::underflow_error);

  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  EXPECT_EQ(list.pop_back(), 30);
  ExpectDoubleListEquals(list, {10, 20});
  EXPECT_EQ(list.pop_back(), 20);
  ExpectDoubleListEquals(list, {10});
  EXPECT_EQ(list.pop_back(), 10);
  ExpectDoubleListEquals(list, {});

  list.push_front(77);
  ExpectDoubleListEquals(list, {77});
}

// ============================================================
//  Операции с узлами и индексами
// ============================================================

TEST(DoubleListNodeOps, InsertAfterAndBefore) {
  DoubleLinkedList<int> empty;
  ASSERT_THROW(empty.insert_after(nullptr, 1), std::invalid_argument);
  ASSERT_THROW(empty.insert_before(nullptr, 1), std::invalid_argument);

  DoubleLinkedList<int> list{20, 40};
  Node<int>* first = list.insert_before(list.head(), 10);
  EXPECT_EQ(list.head(), first);
  ExpectDoubleListEquals(list, {10, 20, 40});

  Node<int>* middle = list.insert_before(list.tail(), 30);
  EXPECT_EQ(middle->data, 30);
  ExpectDoubleListEquals(list, {10, 20, 30, 40});

  Node<int>* last = list.insert_after(list.tail(), 50);
  EXPECT_EQ(list.tail(), last);
  ExpectDoubleListEquals(list, {10, 20, 30, 40, 50});

  list.insert_after(first, 15);
  ExpectDoubleListEquals(list, {10, 15, 20, 30, 40, 50});
}

TEST(DoubleListNodeOps, EraseAfterAndEraseNode) {
  DoubleLinkedList<int> empty;
  ASSERT_THROW(empty.erase_after(nullptr), std::invalid_argument);
  ASSERT_THROW(empty.erase_node(nullptr), std::invalid_argument);

  DoubleLinkedList<int> list{1, 2, 3, 4, 5};
  ASSERT_THROW(list.erase_after(list.tail()), std::out_of_range);

  EXPECT_EQ(list.erase_after(list.head()), 2);
  ExpectDoubleListEquals(list, {1, 3, 4, 5});

  EXPECT_EQ(list.erase_node(list.head()->next), 3);  // середина
  ExpectDoubleListEquals(list, {1, 4, 5});

  EXPECT_EQ(list.erase_node(list.head()), 1);  // голова
  ExpectDoubleListEquals(list, {4, 5});

  EXPECT_EQ(list.erase_node(list.tail()), 5);  // хвост
  ExpectDoubleListEquals(list, {4});

  EXPECT_EQ(list.erase_node(list.head()), 4);  // единственный
  ExpectDoubleListEquals(list, {});
}

TEST(DoubleListIndexedOps, InsertAndEraseAcrossBothHalves) {
  DoubleLinkedList<int> list;
  list.insert(0, 30);
  list.insert(0, 10);
  list.insert(2, 50);
  list.insert(1, 20);
  list.insert(3, 40);
  ExpectDoubleListEquals(list, {10, 20, 30, 40, 50});

  ASSERT_THROW(list.insert(6, 60), std::out_of_range);
  ASSERT_THROW(list.erase(5), std::out_of_range);

  EXPECT_EQ(list.erase(3), 40);  // вторая половина
  ExpectDoubleListEquals(list, {10, 20, 30, 50});
  EXPECT_EQ(list.erase(1), 20);  // первая половина
  ExpectDoubleListEquals(list, {10, 30, 50});
  EXPECT_EQ(list.erase(2), 50);  // последний
  ExpectDoubleListEquals(list, {10, 30});
  EXPECT_EQ(list.erase(0), 10);  // первый
  ExpectDoubleListEquals(list, {30});
  EXPECT_EQ(list.erase(0), 30);  // единственный
  ExpectDoubleListEquals(list, {});
}

// ============================================================
//  Доступ, копирование, перемещение, поиск, время жизни
// ============================================================

TEST(DoubleListAccess, FrontBackAtAndErrors) {
  DoubleLinkedList<int> empty;
  const DoubleLinkedList<int>& cempty = empty;
  ASSERT_THROW(empty.front(), std::underflow_error);
  ASSERT_THROW(empty.back(), std::underflow_error);
  ASSERT_THROW(cempty.front(), std::underflow_error);
  ASSERT_THROW(cempty.back(), std::underflow_error);
  ASSERT_THROW(empty.at(0), std::out_of_range);
  ASSERT_THROW(cempty[0], std::out_of_range);

  DoubleLinkedList<int> list{1, 2, 3, 4, 5};
  list.front() = 10;
  list[2] = 30;
  list.back() = 50;
  ExpectDoubleListEquals(list, {10, 2, 30, 4, 50});

  const DoubleLinkedList<int>& clist = list;
  EXPECT_EQ(clist.at(0), 10);
  EXPECT_EQ(clist.at(3), 4);
  EXPECT_EQ(clist.at(4), 50);
  ASSERT_THROW(clist.at(5), std::out_of_range);
}

TEST(DoubleListCopyMove, CopyMoveAndSwap) {
  DoubleLinkedList<int> a{1, 2, 3};
  DoubleLinkedList<int> copy(a);
  ExpectDoubleListEquals(copy, {1, 2, 3});
  EXPECT_NE(copy.head(), a.head());
  EXPECT_NE(copy.tail(), a.tail());

  copy.push_back(4);
  copy.front() = 99;
  ExpectDoubleListEquals(a, {1, 2, 3});
  ExpectDoubleListEquals(copy, {99, 2, 3, 4});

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
}

TEST(DoubleListFindCompare, FindEqualityAndLifetime) {
  DoubleLinkedList<int> list{5, 10, 15, 10};
  EXPECT_EQ(list.find(10), list.head()->next);
  EXPECT_EQ(list.find(999), nullptr);

  const DoubleLinkedList<int>& clist = list;
  EXPECT_EQ(clist.find(15), list.tail()->prev);
  EXPECT_EQ(clist.find(0), nullptr);

  DoubleLinkedList<int> same{5, 10, 15, 10};
  DoubleLinkedList<int> diff{5, 10, 15, 20};
  EXPECT_TRUE(list == same);
  EXPECT_FALSE(list != same);
  EXPECT_TRUE(list != diff);

  DLLLifetimeTracker::live_count = 0;
  {
    DoubleLinkedList<DLLLifetimeTracker> tracked;
    tracked.push_back(DLLLifetimeTracker(1));
    tracked.push_front(DLLLifetimeTracker(0));
    tracked.insert_before(tracked.tail(), DLLLifetimeTracker(2));
    EXPECT_EQ(DLLLifetimeTracker::live_count, 3);

    DoubleLinkedList<DLLLifetimeTracker> copy(tracked);
    EXPECT_EQ(DLLLifetimeTracker::live_count, 6);
    copy.pop_back();
    copy.pop_front();
    EXPECT_EQ(DLLLifetimeTracker::live_count, 4);
    tracked.clear();
    EXPECT_EQ(DLLLifetimeTracker::live_count, 1);
  }
  EXPECT_EQ(DLLLifetimeTracker::live_count, 0);
}

// ============================================================
//  Двунаправленный итератор
// ============================================================

TEST(DoubleListIterators, DereferenceAndModifyElements) {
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

  DoubleLinkedList<int>::Iterator default_it;
  EXPECT_THROW(*default_it, std::out_of_range);
  EXPECT_THROW(*list.end(), std::out_of_range);
  EXPECT_THROW((void)items.end()->id, std::out_of_range);
}

TEST(DoubleListIterators, AssignmentAndComparison) {
  DoubleLinkedList<int> empty;
  EXPECT_TRUE(empty.begin() == empty.end());
  EXPECT_FALSE(empty.begin() != empty.end());
  EXPECT_TRUE(empty.begin() == empty.cbegin());
  EXPECT_TRUE(empty.end() == empty.cend());

  DoubleLinkedList<int> dup{7, 7};
  DoubleLinkedList<int>::Iterator first = dup.begin();
  DoubleLinkedList<int>::Iterator second = dup.begin() + 1;
  EXPECT_EQ(*first, *second);
  EXPECT_FALSE(first == second);
  EXPECT_TRUE(first != second);

  DoubleLinkedList<int>::Iterator it1;
  DoubleLinkedList<int>::Iterator it2;
  it2 = it1 = first;
  EXPECT_TRUE(it1 == first);
  EXPECT_TRUE(it2 == first);
  it1 = it1;
  EXPECT_TRUE(it1 == first);

  *it2 = 70;
  EXPECT_EQ(*first, 70);
  ++it2;
  EXPECT_EQ(*first, 70);
  EXPECT_TRUE(it2 == second);

  it2 = dup.tail();
  EXPECT_EQ(*it2, 7);
  it2 = nullptr;
  EXPECT_TRUE(it2 == dup.end());

  DoubleLinkedList<int>::ConstIterator cit;
  cit = first;
  EXPECT_TRUE(cit == first);
  EXPECT_TRUE(first == cit);
  EXPECT_TRUE(cit != second);
  EXPECT_TRUE(second != cit);
  EXPECT_TRUE(dup.end() == dup.cend());
  EXPECT_TRUE(dup.cend() == dup.end());
}

TEST(DoubleListIterators, PrefixAndPostfixIncrement) {
  DoubleLinkedList<int> list{1, 2, 3};
  DoubleLinkedList<int>::Iterator it = list.begin();

  DoubleLinkedList<int>::Iterator& ref = ++it;
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 2);
  *ref = 20;

  DoubleLinkedList<int>::Iterator old = it++;
  EXPECT_EQ(*old, 20);
  EXPECT_EQ(*it, 3);
  *old = 200;

  *it++ = 300;
  EXPECT_TRUE(it == list.end());
  ExpectDoubleListEquals(list, {1, 200, 300});

  ++it;
  EXPECT_TRUE(it == list.end());
}

TEST(DoubleListIterators, PrefixAndPostfixDecrement) {
  DoubleLinkedList<int> empty;
  DoubleLinkedList<int>::Iterator eit = empty.end();
  --eit;
  EXPECT_TRUE(eit == empty.end());

  DoubleLinkedList<int> single{42};
  DoubleLinkedList<int>::Iterator sit = single.end();
  --sit;
  EXPECT_EQ(*sit, 42);
  --sit;
  EXPECT_TRUE(sit == single.end());
  // Повторный -- за левой границей не должен зацикливаться на tail.
  --sit;
  EXPECT_TRUE(sit == single.end());

  DoubleLinkedList<int> list{1, 2, 3};
  DoubleLinkedList<int>::Iterator it = list.end();
  DoubleLinkedList<int>::Iterator& ref = --it;
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 3);
  *ref = 30;

  DoubleLinkedList<int>::Iterator old = it--;
  EXPECT_EQ(*old, 30);
  EXPECT_EQ(*it, 2);
  *it = 20;

  std::vector<int> reverse_values;
  it = list.end();
  while (it != list.begin()) {
    --it;
    reverse_values.push_back(*it);
  }
  EXPECT_EQ(reverse_values, (std::vector<int>{30, 20, 1}));
}

TEST(DoubleListIterators, PlusPlusEqualsMinusMinusEquals) {
  DoubleLinkedList<int> list{10, 20, 30, 40, 50};
  DoubleLinkedList<int>::Iterator it = list.begin();

  EXPECT_TRUE(it + 0 == it);
  EXPECT_TRUE(0 + it == it);
  EXPECT_TRUE(it - 0 == it);

  DoubleLinkedList<int>::Iterator p = it + 3;
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(*p, 40);
  EXPECT_TRUE(3 + it == p);
  EXPECT_TRUE(it + static_cast<size_t>(3) == p);

  EXPECT_TRUE(p - 3 == list.begin());
  EXPECT_TRUE(list.end() - 1 == (list.begin() + 4));
  EXPECT_TRUE(list.end() - 5 == list.begin());
  EXPECT_TRUE(list.begin() + 100 == list.end());
  EXPECT_TRUE(list.end() - 100 == list.end());

  // Отрицательные шаги двигают в противоположную сторону.
  EXPECT_EQ(*(p + (-2)), 20);
  EXPECT_EQ(*((-2) + p), 20);
  EXPECT_EQ(*(it - (-2)), 30);

  DoubleLinkedList<int>::Iterator& ref_plus = (it += 2);
  EXPECT_EQ(&ref_plus, &it);
  EXPECT_EQ(*it, 30);
  *it = 300;

  DoubleLinkedList<int>::Iterator& ref_minus = (it -= 1);
  EXPECT_EQ(&ref_minus, &it);
  EXPECT_EQ(*it, 20);
  *it = 200;

  it += (-1);
  EXPECT_EQ(*it, 10);
  it -= (-3);
  EXPECT_EQ(*it, 40);
  *it = 400;
  ExpectDoubleListEquals(list, {10, 200, 300, 400, 50});
}

TEST(DoubleListIterators, ForwardAndBackwardStepLoops) {
  DoubleLinkedList<int> even{1, 2, 3, 4};
  std::vector<int> even_fwd;
  for (DoubleLinkedList<int>::iterator it = even.begin();
       it != even.end(); it += 2) {
    even_fwd.push_back(*it);
  }
  EXPECT_EQ(even_fwd, (std::vector<int>{1, 3}));

  std::vector<int> even_bwd;
  for (DoubleLinkedList<int>::iterator it = even.end() - 1;
       it != even.end(); it -= 2) {
    even_bwd.push_back(*it);
  }
  EXPECT_EQ(even_bwd, (std::vector<int>{4, 2}));

  DoubleLinkedList<int> odd{1, 2, 3, 4, 5};
  std::vector<int> odd_bwd;
  for (DoubleLinkedList<int>::iterator it = odd.end() - 1;
       it != odd.end(); it -= 2) {
    odd_bwd.push_back(*it);
  }
  EXPECT_EQ(odd_bwd, (std::vector<int>{5, 3, 1}));
}

TEST(DoubleListIterators, ConstIteratorAllOperations) {
  const DoubleLinkedList<int> list{10, 20, 30, 40};
  DoubleLinkedList<int>::const_iterator cit = list.cend();

  EXPECT_EQ(*(cit - 1), 40);
  EXPECT_EQ(*(cit - 4), 10);
  EXPECT_EQ(*(list.cbegin() + 2), 30);
  EXPECT_EQ(*(2 + list.cbegin()), 30);

  --cit;
  EXPECT_EQ(*cit, 40);
  EXPECT_EQ(*cit--, 40);
  EXPECT_EQ(*cit, 30);
  cit -= 2;
  EXPECT_EQ(*cit, 10);
  cit += 3;
  EXPECT_EQ(*cit, 40);
  EXPECT_TRUE(++cit == list.cend());
  EXPECT_THROW(*list.cend(), std::out_of_range);
}

TEST(DoubleListIterators, CompatibleWithStdReverse) {
  DoubleLinkedList<int> list{1, 2, 3, 4, 5};
  std::reverse(list.begin(), list.end());
  ExpectDoubleListEquals(list, {5, 4, 3, 2, 1});
}
