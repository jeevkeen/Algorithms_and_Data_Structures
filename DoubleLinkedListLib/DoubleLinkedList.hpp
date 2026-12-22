#ifndef DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_
#define DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <typename T>
class DoubleLinkedList {
 private:
  struct Node {
    T data;
    Node* next;
    Node* prev;

    explicit Node(const T& val, Node* nxt = nullptr, Node* prv = nullptr)
        : data(val), next(nxt), prev(prv) {}
  };

  Node* _head;
  Node* _tail;
  size_t _size;

 public:
  template <typename Type>
  class Iterator {
    Type* _cur;
    Type* _tail;

   public:
    explicit Iterator(Type* cur = nullptr, Type* tail = nullptr)
        : _cur(cur), _tail(tail) {}

    auto& operator*() const {
      if (!_cur) throw std::out_of_range("Out of range");
      return _cur->data;
    }

    auto* operator->() const {
      if (!_cur) throw std::out_of_range("Out of range");
      return &_cur->data;
    }

    Iterator& operator=(const Iterator& other) {
      if (this != &other) {
        _cur = other._cur;
        _tail = other._tail;
      }
      return *this;
    }

    bool operator==(const Iterator& other) const { return _cur == other._cur; }
    bool operator!=(const Iterator& other) const { return _cur != other._cur; }

    Iterator& operator++() {
      if (_cur) _cur = _cur->next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator temp = *this;
      ++(*this);
      return temp;
    }

    Iterator& operator--() {
      if (_cur) {
        _cur = _cur->prev;
        if (!_cur) _tail = nullptr;
      } else if (_tail) {
        _cur = _tail;
      }
      return *this;
    }

    Iterator operator--(int) {
      Iterator temp = *this;
      --(*this);
      return temp;
    }

    Iterator& operator+=(int n) {
      if (n < 0) return *this -= -n;
      Type* cur = _cur;
      while (n > 0) {
        if (!cur) throw std::out_of_range("Out of range");
        cur = cur->next;
        --n;
      }
      _cur = cur;
      return *this;
    }

    Iterator operator+(int n) const {
      Iterator temp = *this;
      temp += n;
      return temp;
    }

    Iterator& operator-=(int n) {
      if (n < 0) return *this += -n;
      Type* cur = _cur;
      Type* tail = _tail;
      while (n > 0) {
        if (cur) {
          cur = cur->prev;
          if (!cur) tail = nullptr;
        } else if (tail) {
          cur = tail;
        } else {
          throw std::out_of_range("Out of range");
        }
        --n;
      }
      _cur = cur;
      _tail = tail;
      return *this;
    }

    Iterator operator-(int n) const {
      Iterator temp = *this;
      temp -= n;
      return temp;
    }
  };

  using iterator = Iterator<Node>;
  using const_iterator = Iterator<const Node>;

  iterator begin() { return iterator(_head, _tail); }
  iterator end() { return iterator(nullptr, _tail); }
  const_iterator begin() const { return const_iterator(_head, _tail); }
  const_iterator end() const { return const_iterator(nullptr, _tail); }

  DoubleLinkedList() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}

  DoubleLinkedList(std::initializer_list<T> init)
      : _head(nullptr), _tail(nullptr), _size(0) {
    try {
      for (const T& val : init) push_back(val);
    } catch (...) {
      clear();
      throw;
    }
  }

  DoubleLinkedList(const DoubleLinkedList& other)
      : _head(nullptr), _tail(nullptr), _size(0) {
    try {
      for (Node* cur = other._head; cur; cur = cur->next) {
        push_back(cur->data);
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  DoubleLinkedList(DoubleLinkedList&& other) noexcept
      : _head(other._head), _tail(other._tail), _size(other._size) {
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
  }

  ~DoubleLinkedList() { clear(); }

  DoubleLinkedList& operator=(const DoubleLinkedList& other) {
    if (this != &other) {
      DoubleLinkedList temp(other);
      swap(temp);
    }
    return *this;
  }

  DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept {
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

  void push_back(const T& val) {
    Node* node = new Node(val, nullptr, _tail);
    if (!_head) {
      _head = node;
      _tail = node;
    } else {
      _tail->next = node;
      _tail = node;
    }
    ++_size;
  }

  void push_front(const T& val) {
    Node* node = new Node(val, _head, nullptr);
    if (!_head) {
      _head = node;
      _tail = node;
    } else {
      _head->prev = node;
      _head = node;
    }
    ++_size;
  }

  void insert(size_t index, const T& val) {
    if (index > _size) throw std::out_of_range("Index out of range");
    if (index == 0) {
      push_front(val);
      return;
    }
    if (index == _size) {
      push_back(val);
      return;
    }
    Node* cur = _head;
    for (size_t i = 0; i < index - 1; ++i) cur = cur->next;
    Node* node = new Node(val, cur->next, cur);
    cur->next->prev = node;
    cur->next = node;
    ++_size;
  }

  T pop_front() {
    if (!_head) throw std::underflow_error("Empty list");
    Node* temp = _head;
    T val = temp->data;
    _head = _head->next;
    if (!_head) {
      _tail = nullptr;
    } else {
      _head->prev = nullptr;
    }
    delete temp;
    --_size;
    return val;
  }

  T pop_back() {
    if (!_head) throw std::underflow_error("Empty list");
    Node* temp = _tail;
    T val = temp->data;
    _tail = _tail->prev;
    if (!_tail) {
      _head = nullptr;
    } else {
      _tail->next = nullptr;
    }
    delete temp;
    --_size;
    return val;
  }

  T erase(size_t index) {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == 0) return pop_front();
    if (index == _size - 1) return pop_back();
    Node* cur = _head;
    for (size_t i = 0; i < index; ++i) cur = cur->next;
    T val = cur->data;
    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    delete cur;
    --_size;
    return val;
  }

  T& front() {
    if (!_head) throw std::underflow_error("Empty list");
    return _head->data;
  }

  const T& front() const {
    if (!_head) throw std::underflow_error("Empty list");
    return _head->data;
  }

  T& back() {
    if (!_tail) throw std::underflow_error("Empty list");
    return _tail->data;
  }

  const T& back() const {
    if (!_tail) throw std::underflow_error("Empty list");
    return _tail->data;
  }

  T& operator[](size_t index) {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == _size - 1) return _tail->data;
    Node* cur = _head;
    for (size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->data;
  }

  const T& operator[](size_t index) const {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == _size - 1) return _tail->data;
    const Node* cur = _head;
    for (size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->data;
  }

  size_t size() const noexcept { return _size; }
  bool is_empty() const noexcept { return _size == 0; }

  void swap(DoubleLinkedList& other) noexcept {
    std::swap(_head, other._head);
    std::swap(_tail, other._tail);
    std::swap(_size, other._size);
  }

  void clear() noexcept {
    Node* cur = _head;
    while (cur) {
      Node* next = cur->next;
      delete cur;
      cur = next;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
  }

  bool operator==(const DoubleLinkedList& other) const {
    if (_size != other._size) return false;
    const Node* lhs = _head;
    const Node* rhs = other._head;
    while (lhs) {
      if (!(lhs->data == rhs->data)) return false;
      lhs = lhs->next;
      rhs = rhs->next;
    }
    return true;
  }

  bool operator!=(const DoubleLinkedList& other) const {
    return !(*this == other);
  }
};

#endif  // DOUBLELINKEDLISTLIB_DOUBLELINKEDLIST_HPP_
