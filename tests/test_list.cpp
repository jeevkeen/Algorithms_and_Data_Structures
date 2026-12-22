// Copyright 2026 Aleks

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../ListLib/List.hpp"

namespace {

template <class T>
void VerifyListInvariants(const List<T>& list) {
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
  EXPECT_EQ(list.tail()->next, nullptr);

  if (n == 1) {
    EXPECT_EQ(list.head(), list.tail());
    EXPECT_EQ(list.head()->next, nullptr);
    return;
  }

  const TNode<T>* current = list.head();
  const TNode<T>* last = nullptr;
  size_t count = 0;
  while (current != nullptr && count <= n) {
    last = current;
    current = current->next;
    ++count;
  }

  EXPECT_EQ(current, nullptr);  // Нет цикла в цепочке узлов.
  EXPECT_EQ(count, n);
  EXPECT_EQ(last, list.tail());
}

template <class T>
void ExpectListEquals(const List<T>& list, const std::vector<T>& expected) {
  VerifyListInvariants(list);
  ASSERT_EQ(list.size(), expected.size());
  if (!expected.empty()) {
    EXPECT_EQ(list.front(), expected.front());
    EXPECT_EQ(list.back(), expected.back());
  }

  const TNode<T>* current = list.head();
  for (size_t i = 0; i < expected.size(); ++i) {
    ASSERT_NE(current, nullptr);
    EXPECT_EQ(current->data, expected[i]);
    EXPECT_EQ(list.at(i), expected[i]);
    EXPECT_EQ(list[i], expected[i]);
    current = current->next;
  }
  EXPECT_EQ(current, nullptr);
}

struct LifetimeTracker {
  static int live_count;
  int value;

  LifetimeTracker() : value(0) {
    ++live_count;
  }

  explicit LifetimeTracker(int v) : value(v) {
    ++live_count;
  }

  LifetimeTracker(const LifetimeTracker& other) : value(other.value) {
    ++live_count;
  }

  LifetimeTracker(LifetimeTracker&& other) noexcept : value(other.value) {
    ++live_count;
  }

  LifetimeTracker& operator=(const LifetimeTracker& other) {
    value = other.value;
    return *this;
  }

  LifetimeTracker& operator=(LifetimeTracker&& other) noexcept {
    value = other.value;
    return *this;
  }

  ~LifetimeTracker() {
    --live_count;
  }

  bool operator==(const LifetimeTracker& other) const {
    return value == other.value;
  }
};

int LifetimeTracker::live_count = 0;

}  // namespace

// ============================================================
//  Конструкторы
// ============================================================

TEST(ListConstructor, DefaultIsEmpty) {
  List<int> list;
  ExpectListEquals(list, {});
}

TEST(ListConstructor, InitializerListEmpty) {
  List<int> list{};
  ExpectListEquals(list, {});
}

TEST(ListConstructor, InitializerListSingleElement) {
  List<int> list{42};
  ExpectListEquals(list, {42});
  EXPECT_EQ(list.head(), list.tail());
}

TEST(ListConstructor, InitializerListMultipleElements) {
  List<int> list{10, 20, 30, 40};
  ExpectListEquals(list, {10, 20, 30, 40});
  EXPECT_NE(list.head(), list.tail());
}

// ============================================================
//  push_front / push_back
// ============================================================

TEST(ListPush, PushFrontIntoEmptyUpdatesHeadAndTail) {
  List<int> list;
  list.push_front(7);
  ExpectListEquals(list, {7});
  EXPECT_EQ(list.head(), list.tail());

  // Следующий push_back должен прицепиться к _tail, обновленному push_front.
  list.push_back(8);
  ExpectListEquals(list, {7, 8});
}

TEST(ListPush, PushFrontMultipleElements) {
  List<int> list;
  list.push_front(3);
  VerifyListInvariants(list);
  list.push_front(2);
  VerifyListInvariants(list);
  list.push_front(1);
  ExpectListEquals(list, {1, 2, 3});
}

TEST(ListPush, PushBackIntoEmptyUpdatesHeadAndTail) {
  List<int> list;
  list.push_back(9);
  ExpectListEquals(list, {9});
  EXPECT_EQ(list.head(), list.tail());

  EXPECT_EQ(list.pop_front(), 9);
  ExpectListEquals(list, {});
}

TEST(ListPush, PushBackMultipleElements) {
  List<int> list;
  for (int i = 1; i <= 5; ++i) {
    list.push_back(i * 10);
    VerifyListInvariants(list);
  }
  ExpectListEquals(list, {10, 20, 30, 40, 50});
}

// ============================================================
//  pop_front / pop_back
// ============================================================

TEST(ListPop, PopFrontEmptyThrows) {
  List<int> list;
  ASSERT_THROW(list.pop_front(), std::underflow_error);
  VerifyListInvariants(list);
}

TEST(ListPop, PopFrontSingleElementResetsHeadAndTail) {
  List<int> list{55};
  EXPECT_EQ(list.pop_front(), 55);
  ExpectListEquals(list, {});

  list.push_back(66);
  ExpectListEquals(list, {66});
}

TEST(ListPop, PopFrontMultipleElements) {
  List<int> list{1, 2, 3};
  EXPECT_EQ(list.pop_front(), 1);
  ExpectListEquals(list, {2, 3});
  EXPECT_EQ(list.pop_front(), 2);
  ExpectListEquals(list, {3});
  EXPECT_EQ(list.pop_front(), 3);
  ExpectListEquals(list, {});
}

TEST(ListPop, PopBackEmptyThrows) {
  List<int> list;
  ASSERT_THROW(list.pop_back(), std::underflow_error);
  VerifyListInvariants(list);
}

TEST(ListPop, PopBackSingleElementResetsHeadAndTail) {
  List<int> list{99};
  EXPECT_EQ(list.pop_back(), 99);
  ExpectListEquals(list, {});

  list.push_front(100);
  ExpectListEquals(list, {100});
}

TEST(ListPop, PopBackTwoElementsAndRefill) {
  List<int> list{1, 2};
  EXPECT_EQ(list.pop_back(), 2);
  ExpectListEquals(list, {1});
  EXPECT_EQ(list.head(), list.tail());

  EXPECT_EQ(list.pop_back(), 1);
  ExpectListEquals(list, {});

  list.push_back(10);
  list.push_back(20);
  ExpectListEquals(list, {10, 20});
}

TEST(ListPop, PopBackMultipleElements) {
  List<int> list{10, 20, 30, 40};
  EXPECT_EQ(list.pop_back(), 40);
  ExpectListEquals(list, {10, 20, 30});
  EXPECT_EQ(list.pop_back(), 30);
  ExpectListEquals(list, {10, 20});
  EXPECT_EQ(list.pop_back(), 20);
  ExpectListEquals(list, {10});
  EXPECT_EQ(list.pop_back(), 10);
  ExpectListEquals(list, {});
}

// ============================================================
//  insert_after / erase_after
// ============================================================

TEST(ListNodeOps, InsertAfterNullThrows) {
  List<int> empty;
  ASSERT_THROW(empty.insert_after(nullptr, 1), std::invalid_argument);
  VerifyListInvariants(empty);

  List<int> list{1, 2};
  ASSERT_THROW(list.insert_after(nullptr, 3), std::invalid_argument);
  ExpectListEquals(list, {1, 2});
}

TEST(ListNodeOps, InsertAfterHeadAndMiddle) {
  List<int> list{1, 4};
  TNode<int>* inserted = list.insert_after(list.head(), 2);
  ASSERT_NE(inserted, nullptr);
  EXPECT_EQ(inserted->data, 2);
  ExpectListEquals(list, {1, 2, 4});

  list.insert_after(inserted, 3);
  ExpectListEquals(list, {1, 2, 3, 4});
}

TEST(ListNodeOps, InsertAfterTailUpdatesTail) {
  List<int> list{1, 2};
  TNode<int>* old_tail = list.tail();
  TNode<int>* new_tail = list.insert_after(old_tail, 3);

  ASSERT_NE(new_tail, nullptr);
  EXPECT_EQ(list.tail(), new_tail);
  EXPECT_EQ(old_tail->next, new_tail);
  ExpectListEquals(list, {1, 2, 3});
}

TEST(ListNodeOps, EraseAfterNullAndTailThrow) {
  List<int> list{1, 2};
  ASSERT_THROW(list.erase_after(nullptr), std::invalid_argument);
  ASSERT_THROW(list.erase_after(list.tail()), std::out_of_range);
  ExpectListEquals(list, {1, 2});

  List<int> empty;
  ASSERT_THROW(empty.erase_after(nullptr), std::invalid_argument);
}

TEST(ListNodeOps, EraseAfterMiddle) {
  List<int> list{1, 2, 3, 4};
  EXPECT_EQ(list.erase_after(list.head()), 2);
  ExpectListEquals(list, {1, 3, 4});
}

TEST(ListNodeOps, EraseAfterPrevToTailUpdatesTail) {
  List<int> list{1, 2, 3};
  TNode<int>* second = list.head()->next;
  EXPECT_EQ(list.erase_after(second), 3);
  EXPECT_EQ(list.tail(), second);
  ExpectListEquals(list, {1, 2});

  // Новый tail должен корректно работать с push_back.
  list.push_back(4);
  ExpectListEquals(list, {1, 2, 4});
}

// ============================================================
//  insert / erase по индексу
// ============================================================

TEST(ListIndexedOps, InsertBoundariesAndMiddle) {
  List<int> list;
  list.insert(0, 20);  // в пустой
  ExpectListEquals(list, {20});

  list.insert(0, 10);  // в начало
  ExpectListEquals(list, {10, 20});

  list.insert(2, 40);  // в конец
  ExpectListEquals(list, {10, 20, 40});

  list.insert(2, 30);  // в середину
  ExpectListEquals(list, {10, 20, 30, 40});

  ASSERT_THROW(list.insert(5, 50), std::out_of_range);
  ExpectListEquals(list, {10, 20, 30, 40});
}

TEST(ListIndexedOps, EraseBoundariesAndMiddle) {
  List<int> list{10, 20, 30, 40, 50};
  ASSERT_THROW(list.erase(5), std::out_of_range);
  ExpectListEquals(list, {10, 20, 30, 40, 50});

  EXPECT_EQ(list.erase(0), 10);  // первый
  ExpectListEquals(list, {20, 30, 40, 50});

  EXPECT_EQ(list.erase(3), 50);  // последний
  ExpectListEquals(list, {20, 30, 40});

  EXPECT_EQ(list.erase(1), 30);  // средний
  ExpectListEquals(list, {20, 40});

  EXPECT_EQ(list.erase(1), 40);
  ExpectListEquals(list, {20});

  EXPECT_EQ(list.erase(0), 20);  // единственный
  ExpectListEquals(list, {});

  ASSERT_THROW(list.erase(0), std::out_of_range);
}

// ============================================================
//  Доступ к элементам
// ============================================================

TEST(ListAccess, FrontBackAndIndexThrowOnInvalid) {
  List<int> empty;
  const List<int>& cempty = empty;

  ASSERT_THROW(empty.front(), std::underflow_error);
  ASSERT_THROW(empty.back(), std::underflow_error);
  ASSERT_THROW(cempty.front(), std::underflow_error);
  ASSERT_THROW(cempty.back(), std::underflow_error);
  ASSERT_THROW(empty.at(0), std::out_of_range);
  ASSERT_THROW(cempty.at(0), std::out_of_range);
  ASSERT_THROW(empty[0], std::out_of_range);
  ASSERT_THROW(cempty[0], std::out_of_range);
}

TEST(ListAccess, MutableAndConstAccess) {
  List<int> list{1, 2, 3};
  list.front() = 10;
  list.back() = 30;
  list[1] = 20;
  ExpectListEquals(list, {10, 20, 30});

  const List<int>& clist = list;
  EXPECT_EQ(clist.front(), 10);
  EXPECT_EQ(clist.back(), 30);
  EXPECT_EQ(clist.at(0), 10);
  EXPECT_EQ(clist.at(1), 20);
  EXPECT_EQ(clist.at(2), 30);
  EXPECT_EQ(clist[2], 30);
  ASSERT_THROW(clist.at(3), std::out_of_range);
}

// ============================================================
//  Копирование, перемещение и обмен
// ============================================================

TEST(ListCopyMove, CopyConstructorIsDeep) {
  List<int> original{1, 2, 3};
  List<int> copy(original);

  ExpectListEquals(copy, {1, 2, 3});
  EXPECT_NE(copy.head(), original.head());
  EXPECT_NE(copy.tail(), original.tail());

  copy.push_back(4);
  copy.front() = 100;

  ExpectListEquals(original, {1, 2, 3});
  ExpectListEquals(copy, {100, 2, 3, 4});
}

TEST(ListCopyMove, CopyEmptyAndSingleElement) {
  List<int> empty;
  List<int> empty_copy(empty);
  ExpectListEquals(empty_copy, {});

  List<int> single{7};
  List<int> single_copy(single);
  ExpectListEquals(single_copy, {7});
  EXPECT_NE(single_copy.head(), single.head());
}

TEST(ListCopyMove, CopyAssignmentHandlesAllCases) {
  List<int> a{1, 2, 3};
  List<int> b{99};

  b = a;
  ExpectListEquals(b, {1, 2, 3});
  EXPECT_NE(b.head(), a.head());
  EXPECT_NE(b.tail(), a.tail());

  b.push_back(4);
  ExpectListEquals(a, {1, 2, 3});
  ExpectListEquals(b, {1, 2, 3, 4});

  b = b;  // Самоприсваивание.
  ExpectListEquals(b, {1, 2, 3, 4});

  List<int> empty;
  b = empty;
  ExpectListEquals(b, {});
}

TEST(ListCopyMove, MoveConstructorLeavesSourceValidEmpty) {
  List<int> source{10, 20, 30};
  List<int> dest(std::move(source));

  ExpectListEquals(dest, {10, 20, 30});
  ExpectListEquals(source, {});

  source.push_back(1);
  ExpectListEquals(source, {1});
}

TEST(ListCopyMove, MoveAssignmentLeavesSourceValidEmpty) {
  List<int> source{10, 20, 30};
  List<int> dest{1, 2};

  dest = std::move(source);
  ExpectListEquals(dest, {10, 20, 30});
  ExpectListEquals(source, {});

  source.push_front(5);
  ExpectListEquals(source, {5});
}

TEST(ListCopyMove, SwapExchangesAllState) {
  List<int> a{1, 2};
  List<int> b{10, 20, 30};

  a.swap(b);
  ExpectListEquals(a, {10, 20, 30});
  ExpectListEquals(b, {1, 2});
}

// ============================================================
//  Поиск, сравнение, итераторы, типы
// ============================================================

TEST(ListFindAndCompare, FindExistingAndMissing) {
  List<int> list{5, 10, 15, 10};
  TNode<int>* found = list.find(10);
  ASSERT_NE(found, nullptr);
  EXPECT_EQ(found, list.head()->next);
  EXPECT_EQ(found->data, 10);

  EXPECT_EQ(list.find(999), nullptr);

  const List<int>& clist = list;
  const TNode<int>* cfound = clist.find(15);
  ASSERT_NE(cfound, nullptr);
  EXPECT_EQ(cfound->data, 15);
  EXPECT_EQ(clist.find(0), nullptr);
}

TEST(ListFindAndCompare, EqualityAndInequality) {
  List<int> a{1, 2, 3};
  List<int> b{1, 2, 3};
  List<int> c{1, 2, 4};
  List<int> d{1, 2};

  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
  EXPECT_FALSE(a == c);
  EXPECT_TRUE(a != c);
  EXPECT_FALSE(a == d);
  EXPECT_TRUE(a != d);
}

TEST(ListIterators, ForwardAndConstIteration) {
  List<int> list{1, 2, 3, 4};
  std::vector<int> values;
  for (int value : list) {
    values.push_back(value);
  }
  EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4}));

  for (List<int>::Iterator it = list.begin(); it != list.end(); ++it) {
    *it *= 2;
  }
  ExpectListEquals(list, {2, 4, 6, 8});

  std::vector<int> cvalues;
  for (List<int>::ConstIterator it = list.cbegin();
       it != list.cend(); it++) {
    cvalues.push_back(*it);
  }
  EXPECT_EQ(cvalues, (std::vector<int>{2, 4, 6, 8}));

  EXPECT_THROW(*list.end(), std::out_of_range);
  EXPECT_THROW(*list.cend(), std::out_of_range);
}

TEST(ListIterators, DereferenceAndModifyElements) {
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
  items.begin()->name = "alpha";
  (items.begin() + 1)->name = "beta";
  EXPECT_EQ(items.front().id, 100);
  EXPECT_EQ(items.front().name, "alpha");
  EXPECT_EQ(items.back().name, "beta");

  List<std::string> words{"hi", "world"};
  words.begin()->append("!");
  EXPECT_EQ(words.front(), "hi!");

  List<int>::Iterator default_it;
  EXPECT_THROW(*default_it, std::out_of_range);
  EXPECT_THROW((void)items.end()->id, std::out_of_range);
  EXPECT_THROW(*list.end(), std::out_of_range);
}

TEST(ListIterators, AssignmentOperators) {
  List<int> list{1, 2, 3};
  List<int>::Iterator it1 = list.begin();
  List<int>::Iterator it2;
  List<int>::Iterator it3;

  it3 = it2 = it1;
  EXPECT_TRUE(it2 == it1);
  EXPECT_TRUE(it3 == it1);

  // Самоприсваивание сохраняет позицию.
  it1 = it1;
  EXPECT_TRUE(it1 == list.begin());

  // Сдвиг копии не влияет на исходный итератор, данные узла общие.
  *it2 = 10;
  EXPECT_EQ(*it1, 10);
  ++it2;
  EXPECT_EQ(*it1, 10);
  EXPECT_EQ(*it2, 2);
  EXPECT_TRUE(it1 != it2);

  // Присваивание указателя на узел и конвертация Iterator -> ConstIterator.
  it2 = list.tail();
  EXPECT_EQ(*it2, 3);
  it2 = nullptr;
  EXPECT_TRUE(it2 == list.end());

  List<int>::ConstIterator cit;
  cit = it1;
  EXPECT_TRUE(cit == it1);
  EXPECT_EQ(*cit, 10);
  cit = nullptr;
  EXPECT_TRUE(cit == list.cend());
}

TEST(ListIterators, EqualityAndInequality) {
  List<int> empty;
  EXPECT_TRUE(empty.begin() == empty.end());
  EXPECT_FALSE(empty.begin() != empty.end());
  EXPECT_TRUE(empty.begin() == List<int>::Iterator());
  EXPECT_TRUE(empty.begin() == empty.cbegin());
  EXPECT_TRUE(empty.end() == empty.cend());

  // Разные узлы с одинаковым значением имеют неравные итераторы.
  List<int> dup{5, 5};
  List<int>::Iterator first = dup.begin();
  List<int>::Iterator second = dup.begin() + 1;
  EXPECT_EQ(*first, *second);
  EXPECT_FALSE(first == second);
  EXPECT_TRUE(first != second);

  List<int>::ConstIterator cfirst = dup.cbegin();
  List<int>::ConstIterator csecond = dup.cbegin() + 1;
  EXPECT_TRUE(first == cfirst);
  EXPECT_TRUE(cfirst == first);
  EXPECT_TRUE(first != csecond);
  EXPECT_TRUE(csecond != first);
  EXPECT_TRUE(dup.end() == dup.cend());
  EXPECT_TRUE(dup.cend() == dup.end());
}

TEST(ListIterators, PrefixAndPostfixIncrement) {
  List<int> list{1, 2, 3};
  List<int>::Iterator it = list.begin();

  List<int>::Iterator& ref = ++it;
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 2);
  *ref = 20;
  ExpectListEquals(list, {1, 20, 3});

  List<int>::Iterator old = it++;
  EXPECT_EQ(*old, 20);
  EXPECT_EQ(*it, 3);
  EXPECT_TRUE(old != it);

  *old = 200;
  ExpectListEquals(list, {1, 200, 3});

  *it++ = 300;
  EXPECT_TRUE(it == list.end());
  ExpectListEquals(list, {1, 200, 300});

  // Повторный ++ на end() безопасен и оставляет итератор в end().
  ++it;
  EXPECT_TRUE(it == list.end());
  EXPECT_TRUE(it++ == list.end());
  EXPECT_TRUE(it == list.end());
}

TEST(ListIterators, PlusAndPlusEquals) {
  List<int> list{10, 20, 30, 40};
  List<int>::Iterator it = list.begin();

  EXPECT_TRUE(it + 0 == it);
  EXPECT_TRUE(0 + it == it);

  List<int>::Iterator shifted = it + 2;
  EXPECT_EQ(*it, 10);  // it не изменился
  EXPECT_EQ(*shifted, 30);
  EXPECT_TRUE(2 + it == shifted);
  EXPECT_TRUE(it + static_cast<size_t>(2) == shifted);

  *(it + 2) = 300;
  ExpectListEquals(list, {10, 20, 300, 40});

  EXPECT_TRUE(it + 4 == list.end());
  EXPECT_TRUE(it + 100 == list.end());

  List<int>::Iterator& ref = (it += 2);
  EXPECT_EQ(&ref, &it);
  EXPECT_EQ(*it, 300);

  *((it = list.begin()) += 1) = 200;
  ExpectListEquals(list, {10, 200, 300, 40});

  it = list.begin();
  (it += 1) += 2;
  EXPECT_EQ(*it, 40);

  // Отрицательный сдвиг выбрасывает исключение и не меняет итератор.
  it = list.begin() + 1;
  EXPECT_THROW(it + (-1), std::out_of_range);
  EXPECT_THROW((-1) + it, std::out_of_range);
  EXPECT_THROW(it += -1, std::out_of_range);
  EXPECT_EQ(*it, 200);
}

TEST(ListIterators, StepLoopEvenAndOddLengths) {
  List<int> even{1, 2, 3, 4};
  std::vector<int> even_picked;
  for (List<int>::Iterator it = even.begin(); it != even.end(); it += 2) {
    even_picked.push_back(*it);
  }
  EXPECT_EQ(even_picked, (std::vector<int>{1, 3}));

  List<int> odd{1, 2, 3, 4, 5};
  std::vector<int> odd_picked;
  for (List<int>::Iterator it = odd.begin(); it != odd.end(); it += 2) {
    odd_picked.push_back(*it);
  }
  EXPECT_EQ(odd_picked, (std::vector<int>{1, 3, 5}));
}

TEST(ListIterators, ConstIteratorPlusAndPlusEquals) {
  const List<int> list{10, 20, 30, 40};
  List<int>::const_iterator cit = list.cbegin();

  EXPECT_EQ(*(cit + 0), 10);
  EXPECT_EQ(*(cit + 3), 40);
  EXPECT_EQ(*(2 + cit), 30);
  EXPECT_TRUE(cit + 4 == list.cend());
  EXPECT_TRUE(cit + 50 == list.cend());

  cit += 2;
  EXPECT_EQ(*cit, 30);
  EXPECT_THROW(cit + (-1), std::out_of_range);
  EXPECT_THROW((-1) + cit, std::out_of_range);
  EXPECT_THROW(cit += -1, std::out_of_range);
  EXPECT_EQ(*cit, 30);
}

TEST(ListTypes, WorksWithString) {
  List<std::string> list;
  list.push_back("one");
  list.push_front("zero");
  list.push_back("two");
  ExpectListEquals(list, {"zero", "one", "two"});
  EXPECT_EQ(list.pop_back(), "two");
  EXPECT_EQ(list.pop_front(), "zero");
  ExpectListEquals(list, {"one"});
}

// ============================================================
//  Время жизни объектов (отсутствие утечек и двойных delete)
// ============================================================

TEST(ListLifetime, NoLeaksAcrossAllOperations) {
  LifetimeTracker::live_count = 0;
  {
    List<LifetimeTracker> list;
    list.push_back(LifetimeTracker(1));
    list.push_front(LifetimeTracker(0));
    list.push_back(LifetimeTracker(2));
    EXPECT_EQ(LifetimeTracker::live_count, 3);

    list.insert_after(list.tail(), LifetimeTracker(3));
    EXPECT_EQ(LifetimeTracker::live_count, 4);

    List<LifetimeTracker> copy(list);
    EXPECT_EQ(LifetimeTracker::live_count, 8);

    List<LifetimeTracker> moved(std::move(copy));
    EXPECT_EQ(LifetimeTracker::live_count, 8);
    EXPECT_EQ(copy.size(), static_cast<size_t>(0));

    moved.pop_front();
    EXPECT_EQ(LifetimeTracker::live_count, 7);

    moved.pop_back();
    EXPECT_EQ(LifetimeTracker::live_count, 6);

    moved.erase_after(moved.head());
    EXPECT_EQ(LifetimeTracker::live_count, 5);

    list.clear();
    EXPECT_EQ(LifetimeTracker::live_count, 1);
    VerifyListInvariants(list);
  }
  EXPECT_EQ(LifetimeTracker::live_count, 0);
}
