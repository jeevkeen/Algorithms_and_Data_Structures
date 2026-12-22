#ifndef LISTLIB_LIST_HPP_
#define LISTLIB_LIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
  T data;
  TNode* next;

  TNode() : data(), next(nullptr) {}
  explicit TNode(const T& value, TNode* next_node = nullptr)
      : data(value), next(next_node) {}
};

template <class T>
class List {
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  class ConstIterator;

  class Iterator {
    TNode<T>* _current;

   public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    explicit Iterator(TNode<T>* ptr = nullptr) noexcept : _current(ptr) {}
    Iterator(const Iterator& other) noexcept : _current(other._current) {}

    Iterator& operator=(const Iterator& other) noexcept {
      _current = other._current;
      return *this;
    }

    Iterator& operator=(TNode<T>* ptr) noexcept {
      _current = ptr;
      return *this;
    }

    reference operator*() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is null");
      }
      return _current->data;
    }

    pointer operator->() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is null");
      }
      return &_current->data;
    }

    Iterator& operator++() noexcept {
      if (_current != nullptr) {
        _current = _current->next;
      }
      return *this;
    }

    Iterator operator++(int) noexcept {
      Iterator temp(*this);
      ++(*this);
      return temp;
    }

    Iterator& operator+=(difference_type steps) {
      if (steps < 0) {
        throw std::out_of_range("Iterator cannot move backwards");
      }
      while (steps > 0 && _current != nullptr) {
        _current = _current->next;
        --steps;
      }
      return *this;
    }

    Iterator operator+(difference_type steps) const {
      Iterator temp(*this);
      temp += steps;
      return temp;
    }

    friend Iterator operator+(difference_type steps, const Iterator& it) {
      return it + steps;
    }

    bool operator==(const Iterator& other) const noexcept {
      return _current == other._current;
    }

    bool operator!=(const Iterator& other) const noexcept {
      return _current != other._current;
    }

    bool operator==(const ConstIterator& other) const noexcept;
    bool operator!=(const ConstIterator& other) const noexcept;

    TNode<T>* node() const noexcept {
      return _current;
    }
  };

  class ConstIterator {
    const TNode<T>* _current;

   public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    explicit ConstIterator(const TNode<T>* ptr = nullptr) noexcept
        : _current(ptr) {}
    ConstIterator(const ConstIterator& other) noexcept
        : _current(other._current) {}
    explicit ConstIterator(const Iterator& other) noexcept
        : _current(other.node()) {}

    ConstIterator& operator=(const ConstIterator& other) noexcept {
      _current = other._current;
      return *this;
    }

    ConstIterator& operator=(const Iterator& other) noexcept {
      _current = other.node();
      return *this;
    }

    ConstIterator& operator=(const TNode<T>* ptr) noexcept {
      _current = ptr;
      return *this;
    }

    reference operator*() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is null");
      }
      return _current->data;
    }

    pointer operator->() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is null");
      }
      return &_current->data;
    }

    ConstIterator& operator++() noexcept {
      if (_current != nullptr) {
        _current = _current->next;
      }
      return *this;
    }

    ConstIterator operator++(int) noexcept {
      ConstIterator temp(*this);
      ++(*this);
      return temp;
    }

    ConstIterator& operator+=(difference_type steps) {
      if (steps < 0) {
        throw std::out_of_range("Iterator cannot move backwards");
      }
      while (steps > 0 && _current != nullptr) {
        _current = _current->next;
        --steps;
      }
      return *this;
    }

    ConstIterator operator+(difference_type steps) const {
      ConstIterator temp(*this);
      temp += steps;
      return temp;
    }

    friend ConstIterator operator+(difference_type steps,
                                   const ConstIterator& it) {
      return it + steps;
    }

    bool operator==(const ConstIterator& other) const noexcept {
      return _current == other._current;
    }

    bool operator!=(const ConstIterator& other) const noexcept {
      return _current != other._current;
    }

    bool operator==(const Iterator& other) const noexcept {
      return _current == other.node();
    }

    bool operator!=(const Iterator& other) const noexcept {
      return _current != other.node();
    }

    const TNode<T>* node() const noexcept {
      return _current;
    }
  };

  using iterator = Iterator;
  using const_iterator = ConstIterator;

  List() noexcept;
  List(std::initializer_list<T> init);
  List(const List& other);
  List(List&& other) noexcept;
  List& operator=(const List& other);
  List& operator=(List&& other) noexcept;
  ~List();

  void swap(List& other) noexcept;
  void clear() noexcept;

  bool is_empty() const noexcept;
  bool empty() const noexcept;
  size_t size() const noexcept;

  TNode<T>* head() noexcept;
  const TNode<T>* head() const noexcept;
  TNode<T>* tail() noexcept;
  const TNode<T>* tail() const noexcept;

  T& front();
  const T& front() const;
  T& back();
  const T& back() const;

  T& at(size_t index);
  const T& at(size_t index) const;
  T& operator[](size_t index);
  const T& operator[](size_t index) const;

  void push_front(const T& value);
  void push_back(const T& value);
  TNode<T>* insert_after(TNode<T>* node, const T& value);
  void insert(size_t index, const T& value);

  T pop_front();
  T pop_back();
  T erase_after(TNode<T>* node);
  T erase(size_t index);

  TNode<T>* find(const T& value) noexcept;
  const TNode<T>* find(const T& value) const noexcept;

  bool operator==(const List& other) const;
  bool operator!=(const List& other) const;

  Iterator begin() noexcept;
  Iterator end() noexcept;
  ConstIterator begin() const noexcept;
  ConstIterator end() const noexcept;
  ConstIterator cbegin() const noexcept;
  ConstIterator cend() const noexcept;
};

template <class T>
bool List<T>::Iterator::operator==(const ConstIterator& other) const noexcept {
  return _current == other.node();
}

template <class T>
bool List<T>::Iterator::operator!=(const ConstIterator& other) const noexcept {
  return _current != other.node();
}

template <class T>
List<T>::List() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}

template <class T>
List<T>::List(std::initializer_list<T> init)
    : _head(nullptr), _tail(nullptr), _size(0) {
  try {
    for (const T& value : init) {
      push_back(value);
    }
  } catch (...) {
    clear();
    throw;
  }
}

template <class T>
List<T>::List(const List<T>& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
  try {
    TNode<T>* current = other._head;
    while (current != nullptr) {
      push_back(current->data);
      current = current->next;
    }
  } catch (...) {
    clear();
    throw;
  }
}

template <class T>
List<T>::List(List<T>&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}

template <class T>
List<T>& List<T>::operator=(const List<T>& other) {
  if (this != &other) {
    List<T> temp(other);
    swap(temp);
  }
  return *this;
}

template <class T>
List<T>& List<T>::operator=(List<T>&& other) noexcept {
  if (this != &other) {
    clear();
    _head = other._head;
    _tail = other._tail;
    _size = other._size;
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
  }
  return *this;
}

template <class T>
List<T>::~List() {
  clear();
}

template <class T>
void List<T>::swap(List<T>& other) noexcept {
  std::swap(_head, other._head);
  std::swap(_tail, other._tail);
  std::swap(_size, other._size);
}

template <class T>
void List<T>::clear() noexcept {
  TNode<T>* current = _head;
  while (current != nullptr) {
    TNode<T>* next_node = current->next;
    delete current;
    current = next_node;
  }
  _head = nullptr;
  _tail = nullptr;
  _size = 0;
}

template <class T>
bool List<T>::is_empty() const noexcept {
  return _size == 0;
}

template <class T>
bool List<T>::empty() const noexcept {
  return _size == 0;
}

template <class T>
size_t List<T>::size() const noexcept {
  return _size;
}

template <class T>
TNode<T>* List<T>::head() noexcept {
  return _head;
}

template <class T>
const TNode<T>* List<T>::head() const noexcept {
  return _head;
}

template <class T>
TNode<T>* List<T>::tail() noexcept {
  return _tail;
}

template <class T>
const TNode<T>* List<T>::tail() const noexcept {
  return _tail;
}

template <class T>
T& List<T>::front() {
  if (_head == nullptr) {
    throw std::underflow_error("Error front: list is empty");
  }
  return _head->data;
}

template <class T>
const T& List<T>::front() const {
  if (_head == nullptr) {
    throw std::underflow_error("Error front: list is empty");
  }
  return _head->data;
}

template <class T>
T& List<T>::back() {
  if (_tail == nullptr) {
    throw std::underflow_error("Error back: list is empty");
  }
  return _tail->data;
}

template <class T>
const T& List<T>::back() const {
  if (_tail == nullptr) {
    throw std::underflow_error("Error back: list is empty");
  }
  return _tail->data;
}

template <class T>
T& List<T>::at(size_t index) {
  if (index >= _size) {
    throw std::out_of_range("Error at: index out of range");
  }
  if (index == _size - 1) {
    return _tail->data;
  }
  TNode<T>* current = _head;
  for (size_t i = 0; i < index; ++i) {
    current = current->next;
  }
  return current->data;
}

template <class T>
const T& List<T>::at(size_t index) const {
  if (index >= _size) {
    throw std::out_of_range("Error at: index out of range");
  }
  if (index == _size - 1) {
    return _tail->data;
  }
  const TNode<T>* current = _head;
  for (size_t i = 0; i < index; ++i) {
    current = current->next;
  }
  return current->data;
}

template <class T>
T& List<T>::operator[](size_t index) {
  return at(index);
}

template <class T>
const T& List<T>::operator[](size_t index) const {
  return at(index);
}

template <class T>
void List<T>::push_front(const T& value) {
  TNode<T>* new_node = new TNode<T>(value, _head);
  _head = new_node;
  if (_tail == nullptr) {
    _tail = new_node;
  }
  ++_size;
}

template <class T>
void List<T>::push_back(const T& value) {
  TNode<T>* new_node = new TNode<T>(value, nullptr);
  if (_tail == nullptr) {
    _head = new_node;
    _tail = new_node;
  } else {
    _tail->next = new_node;
    _tail = new_node;
  }
  ++_size;
}

template <class T>
TNode<T>* List<T>::insert_after(TNode<T>* node, const T& value) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error insert_after: node is null");
  }
  TNode<T>* new_node = new TNode<T>(value, node->next);
  node->next = new_node;
  if (node == _tail) {
    _tail = new_node;
  }
  ++_size;
  return new_node;
}

template <class T>
void List<T>::insert(size_t index, const T& value) {
  if (index > _size) {
    throw std::out_of_range("Error insert: index out of range");
  }
  if (index == 0) {
    push_front(value);
    return;
  }
  if (index == _size) {
    push_back(value);
    return;
  }
  TNode<T>* prev = _head;
  for (size_t i = 0; i < index - 1; ++i) {
    prev = prev->next;
  }
  insert_after(prev, value);
}

template <class T>
T List<T>::pop_front() {
  if (_head == nullptr) {
    throw std::underflow_error("Error pop_front: list is empty");
  }
  TNode<T>* to_delete = _head;
  T value = to_delete->data;
  _head = _head->next;
  if (_head == nullptr) {
    _tail = nullptr;
  }
  delete to_delete;
  --_size;
  return value;
}

template <class T>
T List<T>::pop_back() {
  if (_head == nullptr) {
    throw std::underflow_error("Error pop_back: list is empty");
  }
  TNode<T>* to_delete = _tail;
  T value = to_delete->data;
  if (_head == _tail) {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
  } else {
    TNode<T>* prev = _head;
    while (prev->next != _tail) {
      prev = prev->next;
    }
    prev->next = nullptr;
    _tail = prev;
    --_size;
  }
  delete to_delete;
  return value;
}

template <class T>
T List<T>::erase_after(TNode<T>* node) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error erase_after: node is null");
  }
  if (node->next == nullptr) {
    throw std::out_of_range("Error erase_after: no node after given node");
  }
  TNode<T>* to_delete = node->next;
  T value = to_delete->data;
  node->next = to_delete->next;
  if (to_delete == _tail) {
    _tail = node;
  }
  delete to_delete;
  --_size;
  return value;
}

template <class T>
T List<T>::erase(size_t index) {
  if (index >= _size) {
    throw std::out_of_range("Error erase: index out of range");
  }
  if (index == 0) {
    return pop_front();
  }
  TNode<T>* prev = _head;
  for (size_t i = 0; i < index - 1; ++i) {
    prev = prev->next;
  }
  return erase_after(prev);
}

template <class T>
TNode<T>* List<T>::find(const T& value) noexcept {
  TNode<T>* current = _head;
  while (current != nullptr) {
    if (current->data == value) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

template <class T>
const TNode<T>* List<T>::find(const T& value) const noexcept {
  const TNode<T>* current = _head;
  while (current != nullptr) {
    if (current->data == value) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

template <class T>
bool List<T>::operator==(const List<T>& other) const {
  if (_size != other._size) {
    return false;
  }
  const TNode<T>* lhs = _head;
  const TNode<T>* rhs = other._head;
  while (lhs != nullptr) {
    if (!(lhs->data == rhs->data)) {
      return false;
    }
    lhs = lhs->next;
    rhs = rhs->next;
  }
  return true;
}

template <class T>
bool List<T>::operator!=(const List<T>& other) const {
  return !(*this == other);
}

template <class T>
typename List<T>::Iterator List<T>::begin() noexcept {
  return Iterator(_head);
}

template <class T>
typename List<T>::Iterator List<T>::end() noexcept {
  return Iterator(nullptr);
}

template <class T>
typename List<T>::ConstIterator List<T>::begin() const noexcept {
  return ConstIterator(_head);
}

template <class T>
typename List<T>::ConstIterator List<T>::end() const noexcept {
  return ConstIterator(nullptr);
}

template <class T>
typename List<T>::ConstIterator List<T>::cbegin() const noexcept {
  return ConstIterator(_head);
}

template <class T>
typename List<T>::ConstIterator List<T>::cend() const noexcept {
  return ConstIterator(nullptr);
}

#endif  // LISTLIB_LIST_HPP_
