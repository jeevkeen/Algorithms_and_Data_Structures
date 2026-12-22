#ifndef DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_
#define DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

template <class T>
struct Node {
  T data;
  Node* prev;
  Node* next;

  Node() : data(), prev(nullptr), next(nullptr) {}
  explicit Node(const T& value,
                Node* prev_node = nullptr,
                Node* next_node = nullptr)
      : data(value), prev(prev_node), next(next_node) {}
};

template <class T>
class DoubleLinkedList {
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  class ConstIterator;

  class Iterator {
    Node<T>* _current;
    DoubleLinkedList<T>* _owner;
    bool _at_end;

    friend class DoubleLinkedList<T>;
    friend class ConstIterator;

    Iterator(Node<T>* ptr, DoubleLinkedList<T>* owner, bool at_end) noexcept
        : _current(ptr), _owner(owner), _at_end(at_end) {}

    void step_forward() noexcept {
      if (_current != nullptr) {
        _current = _current->next;
        if (_current == nullptr && _owner != nullptr) {
          _at_end = true;
        }
      }
    }

    void step_backward() noexcept {
      if (_current != nullptr) {
        _current = _current->prev;
      } else if (_at_end) {
        if (_owner != nullptr && _owner->_tail != nullptr) {
          _current = _owner->_tail;
        }
        _at_end = false;
      }
    }

   public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    explicit Iterator(Node<T>* ptr = nullptr) noexcept
        : _current(ptr), _owner(nullptr), _at_end(false) {}
    Iterator(const Iterator& other) noexcept
        : _current(other._current),
          _owner(other._owner),
          _at_end(other._at_end) {}

    Iterator& operator=(const Iterator& other) noexcept {
      _current = other._current;
      _owner = other._owner;
      _at_end = other._at_end;
      return *this;
    }

    Iterator& operator=(Node<T>* ptr) noexcept {
      _current = ptr;
      _owner = nullptr;
      _at_end = false;
      return *this;
    }

    reference operator*() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
      }
      return _current->data;
    }

    pointer operator->() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
      }
      return &_current->data;
    }

    Iterator& operator++() noexcept {
      step_forward();
      return *this;
    }

    Iterator operator++(int) noexcept {
      Iterator temp(*this);
      step_forward();
      return temp;
    }

    Iterator& operator--() noexcept {
      step_backward();
      return *this;
    }

    Iterator operator--(int) noexcept {
      Iterator temp(*this);
      step_backward();
      return temp;
    }

    Iterator& operator+=(difference_type steps) noexcept {
      if (steps > 0) {
        while (steps > 0 && _current != nullptr) {
          step_forward();
          --steps;
        }
      } else if (steps < 0) {
        while (steps < 0 && (_current != nullptr || _at_end)) {
          step_backward();
          ++steps;
        }
      }
      return *this;
    }

    Iterator operator+(difference_type steps) const noexcept {
      Iterator temp(*this);
      temp += steps;
      return temp;
    }

    friend Iterator operator+(difference_type steps,
                              const Iterator& it) noexcept {
      return it + steps;
    }

    Iterator& operator-=(difference_type steps) noexcept {
      if (steps > 0) {
        while (steps > 0 && (_current != nullptr || _at_end)) {
          step_backward();
          --steps;
        }
      } else if (steps < 0) {
        while (steps < 0 && _current != nullptr) {
          step_forward();
          ++steps;
        }
      }
      return *this;
    }

    Iterator operator-(difference_type steps) const noexcept {
      Iterator temp(*this);
      temp -= steps;
      return temp;
    }

    bool operator==(const Iterator& other) const noexcept {
      return _current == other._current;
    }

    bool operator!=(const Iterator& other) const noexcept {
      return _current != other._current;
    }

    bool operator==(const ConstIterator& other) const noexcept;
    bool operator!=(const ConstIterator& other) const noexcept;

    Node<T>* node() const noexcept {
      return _current;
    }
  };

  class ConstIterator {
    const Node<T>* _current;
    const DoubleLinkedList<T>* _owner;
    bool _at_end;

    friend class DoubleLinkedList<T>;

    ConstIterator(const Node<T>* ptr,
                  const DoubleLinkedList<T>* owner,
                  bool at_end) noexcept
        : _current(ptr), _owner(owner), _at_end(at_end) {}

    void step_forward() noexcept {
      if (_current != nullptr) {
        _current = _current->next;
        if (_current == nullptr && _owner != nullptr) {
          _at_end = true;
        }
      }
    }

    void step_backward() noexcept {
      if (_current != nullptr) {
        _current = _current->prev;
      } else if (_at_end) {
        if (_owner != nullptr && _owner->_tail != nullptr) {
          _current = _owner->_tail;
        }
        _at_end = false;
      }
    }

   public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    explicit ConstIterator(const Node<T>* ptr = nullptr) noexcept
        : _current(ptr), _owner(nullptr), _at_end(false) {}
    ConstIterator(const ConstIterator& other) noexcept
        : _current(other._current),
          _owner(other._owner),
          _at_end(other._at_end) {}
    explicit ConstIterator(const Iterator& other) noexcept
        : _current(other._current),
          _owner(other._owner),
          _at_end(other._at_end) {}

    ConstIterator& operator=(const ConstIterator& other) noexcept {
      _current = other._current;
      _owner = other._owner;
      _at_end = other._at_end;
      return *this;
    }

    ConstIterator& operator=(const Iterator& other) noexcept {
      _current = other._current;
      _owner = other._owner;
      _at_end = other._at_end;
      return *this;
    }

    ConstIterator& operator=(const Node<T>* ptr) noexcept {
      _current = ptr;
      _owner = nullptr;
      _at_end = false;
      return *this;
    }

    reference operator*() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
      }
      return _current->data;
    }

    pointer operator->() const {
      if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
      }
      return &_current->data;
    }

    ConstIterator& operator++() noexcept {
      step_forward();
      return *this;
    }

    ConstIterator operator++(int) noexcept {
      ConstIterator temp(*this);
      step_forward();
      return temp;
    }

    ConstIterator& operator--() noexcept {
      step_backward();
      return *this;
    }

    ConstIterator operator--(int) noexcept {
      ConstIterator temp(*this);
      step_backward();
      return temp;
    }

    ConstIterator& operator+=(difference_type steps) noexcept {
      if (steps > 0) {
        while (steps > 0 && _current != nullptr) {
          step_forward();
          --steps;
        }
      } else if (steps < 0) {
        while (steps < 0 && (_current != nullptr || _at_end)) {
          step_backward();
          ++steps;
        }
      }
      return *this;
    }

    ConstIterator operator+(difference_type steps) const noexcept {
      ConstIterator temp(*this);
      temp += steps;
      return temp;
    }

    friend ConstIterator operator+(difference_type steps,
                                   const ConstIterator& it) noexcept {
      return it + steps;
    }

    ConstIterator& operator-=(difference_type steps) noexcept {
      if (steps > 0) {
        while (steps > 0 && (_current != nullptr || _at_end)) {
          step_backward();
          --steps;
        }
      } else if (steps < 0) {
        while (steps < 0 && _current != nullptr) {
          step_forward();
          ++steps;
        }
      }
      return *this;
    }

    ConstIterator operator-(difference_type steps) const noexcept {
      ConstIterator temp(*this);
      temp -= steps;
      return temp;
    }

    bool operator==(const ConstIterator& other) const noexcept {
      return _current == other._current;
    }

    bool operator!=(const ConstIterator& other) const noexcept {
      return _current != other._current;
    }

    bool operator==(const Iterator& other) const noexcept {
      return _current == other._current;
    }

    bool operator!=(const Iterator& other) const noexcept {
      return _current != other._current;
    }

    const Node<T>* node() const noexcept {
      return _current;
    }
  };

  using iterator = Iterator;
  using const_iterator = ConstIterator;

  DoubleLinkedList() noexcept;
  DoubleLinkedList(std::initializer_list<T> init);
  DoubleLinkedList(const DoubleLinkedList& other);
  DoubleLinkedList(DoubleLinkedList&& other) noexcept;
  DoubleLinkedList& operator=(const DoubleLinkedList& other);
  DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept;
  ~DoubleLinkedList();

  void swap(DoubleLinkedList& other) noexcept;
  void clear() noexcept;

  bool is_empty() const noexcept;
  bool empty() const noexcept;
  size_t size() const noexcept;

  Node<T>* head() noexcept;
  const Node<T>* head() const noexcept;
  Node<T>* tail() noexcept;
  const Node<T>* tail() const noexcept;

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
  Node<T>* insert_after(Node<T>* node, const T& value);
  Node<T>* insert_before(Node<T>* node, const T& value);
  void insert(size_t index, const T& value);

  T pop_front();
  T pop_back();
  T erase_after(Node<T>* node);
  T erase_node(Node<T>* node);
  T erase(size_t index);

  Node<T>* find(const T& value) noexcept;
  const Node<T>* find(const T& value) const noexcept;

  bool operator==(const DoubleLinkedList& other) const;
  bool operator!=(const DoubleLinkedList& other) const;

  Iterator begin() noexcept;
  Iterator end() noexcept;
  ConstIterator begin() const noexcept;
  ConstIterator end() const noexcept;
  ConstIterator cbegin() const noexcept;
  ConstIterator cend() const noexcept;

 private:
  Node<T>* node_at(size_t index) const noexcept;
};

template <class T>
bool DoubleLinkedList<T>::Iterator::operator==(
    const ConstIterator& other) const noexcept {
  return _current == other.node();
}

template <class T>
bool DoubleLinkedList<T>::Iterator::operator!=(
    const ConstIterator& other) const noexcept {
  return _current != other.node();
}

template <class T>
DoubleLinkedList<T>::DoubleLinkedList() noexcept
    : _head(nullptr), _tail(nullptr), _size(0) {}

template <class T>
DoubleLinkedList<T>::DoubleLinkedList(std::initializer_list<T> init)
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
DoubleLinkedList<T>::DoubleLinkedList(const DoubleLinkedList<T>& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
  try {
    Node<T>* current = other._head;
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
DoubleLinkedList<T>::DoubleLinkedList(DoubleLinkedList<T>&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}

template <class T>
DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(
    const DoubleLinkedList<T>& other) {
  if (this != &other) {
    DoubleLinkedList<T> temp(other);
    swap(temp);
  }
  return *this;
}

template <class T>
DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(
    DoubleLinkedList<T>&& other) noexcept {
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
DoubleLinkedList<T>::~DoubleLinkedList() {
  clear();
}

template <class T>
void DoubleLinkedList<T>::swap(DoubleLinkedList<T>& other) noexcept {
  std::swap(_head, other._head);
  std::swap(_tail, other._tail);
  std::swap(_size, other._size);
}

template <class T>
void DoubleLinkedList<T>::clear() noexcept {
  Node<T>* current = _head;
  while (current != nullptr) {
    Node<T>* next_node = current->next;
    delete current;
    current = next_node;
  }
  _head = nullptr;
  _tail = nullptr;
  _size = 0;
}

template <class T>
bool DoubleLinkedList<T>::is_empty() const noexcept {
  return _size == 0;
}

template <class T>
bool DoubleLinkedList<T>::empty() const noexcept {
  return _size == 0;
}

template <class T>
size_t DoubleLinkedList<T>::size() const noexcept {
  return _size;
}

template <class T>
Node<T>* DoubleLinkedList<T>::head() noexcept {
  return _head;
}

template <class T>
const Node<T>* DoubleLinkedList<T>::head() const noexcept {
  return _head;
}

template <class T>
Node<T>* DoubleLinkedList<T>::tail() noexcept {
  return _tail;
}

template <class T>
const Node<T>* DoubleLinkedList<T>::tail() const noexcept {
  return _tail;
}

template <class T>
T& DoubleLinkedList<T>::front() {
  if (_head == nullptr) {
    throw std::underflow_error("Error front: list is empty");
  }
  return _head->data;
}

template <class T>
const T& DoubleLinkedList<T>::front() const {
  if (_head == nullptr) {
    throw std::underflow_error("Error front: list is empty");
  }
  return _head->data;
}

template <class T>
T& DoubleLinkedList<T>::back() {
  if (_tail == nullptr) {
    throw std::underflow_error("Error back: list is empty");
  }
  return _tail->data;
}

template <class T>
const T& DoubleLinkedList<T>::back() const {
  if (_tail == nullptr) {
    throw std::underflow_error("Error back: list is empty");
  }
  return _tail->data;
}

template <class T>
Node<T>* DoubleLinkedList<T>::node_at(size_t index) const noexcept {
  Node<T>* current;
  if (index <= _size / 2) {
    current = _head;
    for (size_t i = 0; i < index; ++i) {
      current = current->next;
    }
  } else {
    current = _tail;
    for (size_t i = _size - 1; i > index; --i) {
      current = current->prev;
    }
  }
  return current;
}

template <class T>
T& DoubleLinkedList<T>::at(size_t index) {
  if (index >= _size) {
    throw std::out_of_range("Error at: index out of range");
  }
  return node_at(index)->data;
}

template <class T>
const T& DoubleLinkedList<T>::at(size_t index) const {
  if (index >= _size) {
    throw std::out_of_range("Error at: index out of range");
  }
  return node_at(index)->data;
}

template <class T>
T& DoubleLinkedList<T>::operator[](size_t index) {
  return at(index);
}

template <class T>
const T& DoubleLinkedList<T>::operator[](size_t index) const {
  return at(index);
}

template <class T>
void DoubleLinkedList<T>::push_front(const T& value) {
  Node<T>* new_node = new Node<T>(value, nullptr, _head);
  if (_head == nullptr) {
    _head = new_node;
    _tail = new_node;
  } else {
    _head->prev = new_node;
    _head = new_node;
  }
  ++_size;
}

template <class T>
void DoubleLinkedList<T>::push_back(const T& value) {
  Node<T>* new_node = new Node<T>(value, _tail, nullptr);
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
Node<T>* DoubleLinkedList<T>::insert_after(Node<T>* node, const T& value) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error insert_after: node is null");
  }
  Node<T>* new_node = new Node<T>(value, node, node->next);
  if (node->next != nullptr) {
    node->next->prev = new_node;
  } else {
    _tail = new_node;
  }
  node->next = new_node;
  ++_size;
  return new_node;
}

template <class T>
Node<T>* DoubleLinkedList<T>::insert_before(Node<T>* node, const T& value) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error insert_before: node is null");
  }
  Node<T>* new_node = new Node<T>(value, node->prev, node);
  if (node->prev != nullptr) {
    node->prev->next = new_node;
  } else {
    _head = new_node;
  }
  node->prev = new_node;
  ++_size;
  return new_node;
}

template <class T>
void DoubleLinkedList<T>::insert(size_t index, const T& value) {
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
  insert_before(node_at(index), value);
}

template <class T>
T DoubleLinkedList<T>::pop_front() {
  if (_head == nullptr) {
    throw std::underflow_error("Error pop_front: list is empty");
  }
  Node<T>* to_delete = _head;
  T value = to_delete->data;
  _head = _head->next;
  if (_head != nullptr) {
    _head->prev = nullptr;
  } else {
    _tail = nullptr;
  }
  delete to_delete;
  --_size;
  return value;
}

template <class T>
T DoubleLinkedList<T>::pop_back() {
  if (_tail == nullptr) {
    throw std::underflow_error("Error pop_back: list is empty");
  }
  Node<T>* to_delete = _tail;
  T value = to_delete->data;
  _tail = _tail->prev;
  if (_tail != nullptr) {
    _tail->next = nullptr;
  } else {
    _head = nullptr;
  }
  delete to_delete;
  --_size;
  return value;
}

template <class T>
T DoubleLinkedList<T>::erase_after(Node<T>* node) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error erase_after: node is null");
  }
  if (node->next == nullptr) {
    throw std::out_of_range("Error erase_after: no node after given node");
  }
  Node<T>* to_delete = node->next;
  T value = to_delete->data;
  node->next = to_delete->next;
  if (to_delete->next != nullptr) {
    to_delete->next->prev = node;
  } else {
    _tail = node;
  }
  delete to_delete;
  --_size;
  return value;
}

template <class T>
T DoubleLinkedList<T>::erase_node(Node<T>* node) {
  if (node == nullptr || _head == nullptr) {
    throw std::invalid_argument("Error erase_node: node is null");
  }
  T value = node->data;
  if (node->prev != nullptr) {
    node->prev->next = node->next;
  } else {
    _head = node->next;
  }
  if (node->next != nullptr) {
    node->next->prev = node->prev;
  } else {
    _tail = node->prev;
  }
  delete node;
  --_size;
  return value;
}

template <class T>
T DoubleLinkedList<T>::erase(size_t index) {
  if (index >= _size) {
    throw std::out_of_range("Error erase: index out of range");
  }
  if (index == 0) {
    return pop_front();
  }
  if (index == _size - 1) {
    return pop_back();
  }
  return erase_node(node_at(index));
}

template <class T>
Node<T>* DoubleLinkedList<T>::find(const T& value) noexcept {
  Node<T>* current = _head;
  while (current != nullptr) {
    if (current->data == value) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

template <class T>
const Node<T>* DoubleLinkedList<T>::find(const T& value) const noexcept {
  const Node<T>* current = _head;
  while (current != nullptr) {
    if (current->data == value) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

template <class T>
bool DoubleLinkedList<T>::operator==(const DoubleLinkedList<T>& other) const {
  if (_size != other._size) {
    return false;
  }
  const Node<T>* lhs = _head;
  const Node<T>* rhs = other._head;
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
bool DoubleLinkedList<T>::operator!=(const DoubleLinkedList<T>& other) const {
  return !(*this == other);
}

template <class T>
typename DoubleLinkedList<T>::Iterator DoubleLinkedList<T>::begin() noexcept {
  return Iterator(_head, this, _head == nullptr);
}

template <class T>
typename DoubleLinkedList<T>::Iterator DoubleLinkedList<T>::end() noexcept {
  return Iterator(nullptr, this, true);
}

template <class T>
typename DoubleLinkedList<T>::ConstIterator
DoubleLinkedList<T>::begin() const noexcept {
  return ConstIterator(_head, this, _head == nullptr);
}

template <class T>
typename DoubleLinkedList<T>::ConstIterator
DoubleLinkedList<T>::end() const noexcept {
  return ConstIterator(nullptr, this, true);
}

template <class T>
typename DoubleLinkedList<T>::ConstIterator
DoubleLinkedList<T>::cbegin() const noexcept {
  return ConstIterator(_head, this, _head == nullptr);
}

template <class T>
typename DoubleLinkedList<T>::ConstIterator
DoubleLinkedList<T>::cend() const noexcept {
  return ConstIterator(nullptr, this, true);
}

#endif  // DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_
