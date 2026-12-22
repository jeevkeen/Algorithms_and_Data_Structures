#ifndef LISTLIB_LIST_HPP_
#define LISTLIB_LIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
  T data;
  TNode* next;

  explicit TNode(const T& val, TNode* nxt = nullptr) : data(val), next(nxt) {}
};

template <class T>
class List {
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  template <typename Type>
  class Iterator {
    Type* _cur;

   public:
    explicit Iterator(Type* cur = nullptr) : _cur(cur) {}

    auto& operator*() const {
      if (!_cur) throw std::out_of_range("Out of range");
      return _cur->data;
    }

    auto* operator->() const {
      if (!_cur) throw std::out_of_range("Out of range");
      return &_cur->data;
    }

    Iterator& operator=(const Iterator& other) {
      if (this != &other) _cur = other._cur;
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

    Iterator& operator+=(int n) {
      if (n < 0) throw std::out_of_range("Out of range");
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
  };

  using iterator = Iterator<TNode<T>>;
  using const_iterator = Iterator<const TNode<T>>;

  iterator begin() { return iterator(_head); }
  iterator end() { return iterator(nullptr); }
  const_iterator begin() const { return const_iterator(_head); }
  const_iterator end() const { return const_iterator(nullptr); }

  List() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}

  List(std::initializer_list<T> init)
      : _head(nullptr), _tail(nullptr), _size(0) {
    try {
      for (const T& val : init) push_back(val);
    } catch (...) {
      clear();
      throw;
    }
  }

  List(const List& other) : _head(nullptr), _tail(nullptr), _size(0) {
    try {
      for (TNode<T>* cur = other._head; cur; cur = cur->next) {
        push_back(cur->data);
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  List(List&& other) noexcept
      : _head(other._head), _tail(other._tail), _size(other._size) {
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
  }

  ~List() { clear(); }

  List& operator=(const List& other) {
    if (this != &other) {
      List temp(other);
      swap(temp);
    }
    return *this;
  }

  List& operator=(List&& other) noexcept {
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
    TNode<T>* node = new TNode<T>(val);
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
    TNode<T>* node = new TNode<T>(val, _head);
    if (!_head) _tail = node;
    _head = node;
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
    TNode<T>* cur = _head;
    for (size_t i = 0; i < index - 1; ++i) cur = cur->next;
    cur->next = new TNode<T>(val, cur->next);
    ++_size;
  }

  T pop_front() {
    if (!_head) throw std::underflow_error("Empty list");
    TNode<T>* temp = _head;
    T val = temp->data;
    _head = _head->next;
    if (!_head) _tail = nullptr;
    delete temp;
    --_size;
    return val;
  }

  T pop_back() {
    if (!_head) throw std::underflow_error("Empty list");
    T val = _tail->data;
    if (_head == _tail) {
      delete _head;
      _head = nullptr;
      _tail = nullptr;
    } else {
      TNode<T>* cur = _head;
      while (cur->next != _tail) cur = cur->next;
      delete _tail;
      _tail = cur;
      _tail->next = nullptr;
    }
    --_size;
    return val;
  }

  T erase(size_t index) {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == 0) return pop_front();
    if (index == _size - 1) return pop_back();
    TNode<T>* cur = _head;
    for (size_t i = 0; i < index - 1; ++i) cur = cur->next;
    TNode<T>* to_delete = cur->next;
    T val = to_delete->data;
    cur->next = to_delete->next;
    delete to_delete;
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
    TNode<T>* cur = _head;
    for (size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->data;
  }

  const T& operator[](size_t index) const {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == _size - 1) return _tail->data;
    const TNode<T>* cur = _head;
    for (size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->data;
  }

  size_t size() const noexcept { return _size; }
  bool is_empty() const noexcept { return _size == 0; }

  void swap(List& other) noexcept {
    std::swap(_head, other._head);
    std::swap(_tail, other._tail);
    std::swap(_size, other._size);
  }

  void clear() noexcept {
    TNode<T>* cur = _head;
    while (cur) {
      TNode<T>* next = cur->next;
      delete cur;
      cur = next;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
  }

  bool operator==(const List& other) const {
    if (_size != other._size) return false;
    const TNode<T>* lhs = _head;
    const TNode<T>* rhs = other._head;
    while (lhs) {
      if (!(lhs->data == rhs->data)) return false;
      lhs = lhs->next;
      rhs = rhs->next;
    }
    return true;
  }

  bool operator!=(const List& other) const { return !(*this == other); }
};

#endif  // LISTLIB_LIST_HPP_
