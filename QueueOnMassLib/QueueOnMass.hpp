#ifndef QUEUEONMASSLIB_QUEUEONMASS_HPP_
#define QUEUEONMASSLIB_QUEUEONMASS_HPP_

#include <cstddef>
#include <stdexcept>

namespace QueueOnMass {

template <typename T>
class TQueueOnMass {
 private:
  T* _data;
  size_t _capacity;
  size_t _head;
  size_t _tail;
  size_t _count;

 public:
  explicit TQueueOnMass(size_t capacity = 10);
  TQueueOnMass(const TQueueOnMass& other);
  TQueueOnMass& operator=(const TQueueOnMass& other);
  ~TQueueOnMass();

  void push(const T& val);
  T pop();
  T& front();
  const T& front() const;
  T& back();
  const T& back() const;

  inline bool is_empty() const noexcept;
  inline bool is_full() const noexcept;
  inline size_t size() const noexcept;
  inline size_t capacity() const noexcept;
};

template <typename T>
TQueueOnMass<T>::TQueueOnMass(size_t capacity)
    : _capacity(capacity), _head(0), _tail(0), _count(0) {
  if (capacity == 0) {
    throw std::invalid_argument("Queue capacity must be > 0");
  }
  _data = new T[_capacity];
}

template <typename T>
TQueueOnMass<T>::TQueueOnMass(const TQueueOnMass<T>& other)
    : _capacity(other._capacity),
      _head(0),
      _tail(other._count % other._capacity),
      _count(other._count) {
  _data = new T[_capacity];
  for (size_t i = 0; i < _count; ++i) {
    _data[i] = other._data[(other._head + i) % other._capacity];
  }
}

template <typename T>
TQueueOnMass<T>& TQueueOnMass<T>::operator=(const TQueueOnMass<T>& other) {
  if (this != &other) {
    T* new_data = new T[other._capacity];
    for (size_t i = 0; i < other._count; ++i) {
      new_data[i] = other._data[(other._head + i) % other._capacity];
    }

    delete[] _data;
    _data = new_data;
    _capacity = other._capacity;
    _head = 0;
    _count = other._count;
    _tail = other._count % other._capacity;
  }
  return *this;
}

template <typename T>
TQueueOnMass<T>::~TQueueOnMass() {
  delete[] _data;
}

template <typename T>
void TQueueOnMass<T>::push(const T& val) {
  if (is_full()) {
    throw std::overflow_error("Error push: queue overflow");
  }
  _data[_tail] = val;
  _tail = (_tail + 1) % _capacity;
  ++_count;
}

template <typename T>
T TQueueOnMass<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("Error pop: queue is empty");
  }
  size_t old_head = _head;
  _head = (_head + 1) % _capacity;
  --_count;
  return _data[old_head];
}

template <typename T>
T& TQueueOnMass<T>::front() {
  if (is_empty()) {
    throw std::underflow_error("Error front: queue is empty");
  }
  return _data[_head];
}

template <typename T>
const T& TQueueOnMass<T>::front() const {
  if (is_empty()) {
    throw std::underflow_error("Error front: queue is empty");
  }
  return _data[_head];
}

template <typename T>
T& TQueueOnMass<T>::back() {
  if (is_empty()) {
    throw std::underflow_error("Error back: queue is empty");
  }
  return _data[(_tail + _capacity - 1) % _capacity];
}

template <typename T>
const T& TQueueOnMass<T>::back() const {
  if (is_empty()) {
    throw std::underflow_error("Error back: queue is empty");
  }
  return _data[(_tail + _capacity - 1) % _capacity];
}

template <typename T>
inline bool TQueueOnMass<T>::is_empty() const noexcept {
  return _count == 0;
}

template <typename T>
inline bool TQueueOnMass<T>::is_full() const noexcept {
  return _count == _capacity;
}

template <typename T>
inline size_t TQueueOnMass<T>::size() const noexcept {
  return _count;
}

template <typename T>
inline size_t TQueueOnMass<T>::capacity() const noexcept {
  return _capacity;
}

}  // namespace QueueOnMass

#endif  // QUEUEONMASSLIB_QUEUEONMASS_HPP_
