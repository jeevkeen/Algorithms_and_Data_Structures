#ifndef QUEUEONLISTLIB_QUEUEONLIST_HPP_
#define QUEUEONLISTLIB_QUEUEONLIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>

#include "../ListLib/List.hpp"

namespace QueueOnList {

template <typename T>
class TQueueOnList {
  List<T> _list;

 public:
  TQueueOnList() noexcept = default;
  TQueueOnList(std::initializer_list<T> init);
  TQueueOnList(const TQueueOnList& other) = default;
  TQueueOnList(TQueueOnList&& other) noexcept = default;
  TQueueOnList& operator=(const TQueueOnList& other) = default;
  TQueueOnList& operator=(TQueueOnList&& other) noexcept = default;
  ~TQueueOnList() = default;

  void push(const T& val);
  T pop();
  T& front();
  const T& front() const;
  T& back();
  const T& back() const;

  bool is_empty() const noexcept;
  bool empty() const noexcept;
  size_t size() const noexcept;
  void clear() noexcept;
  void swap(TQueueOnList& other) noexcept;

  bool operator==(const TQueueOnList& other) const;
  bool operator!=(const TQueueOnList& other) const;
};

template <typename T>
using Queue = TQueueOnList<T>;

template <typename T>
TQueueOnList<T>::TQueueOnList(std::initializer_list<T> init) {
  for (const T& val : init) {
    push(val);
  }
}

template <typename T>
void TQueueOnList<T>::push(const T& val) {
  _list.push_back(val);
}

template <typename T>
T TQueueOnList<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("Error pop: queue is empty");
  }
  return _list.pop_front();
}

template <typename T>
T& TQueueOnList<T>::front() {
  if (is_empty()) {
    throw std::underflow_error("Error front: queue is empty");
  }
  return _list.front();
}

template <typename T>
const T& TQueueOnList<T>::front() const {
  if (is_empty()) {
    throw std::underflow_error("Error front: queue is empty");
  }
  return _list.front();
}

template <typename T>
T& TQueueOnList<T>::back() {
  if (is_empty()) {
    throw std::underflow_error("Error back: queue is empty");
  }
  return _list.back();
}

template <typename T>
const T& TQueueOnList<T>::back() const {
  if (is_empty()) {
    throw std::underflow_error("Error back: queue is empty");
  }
  return _list.back();
}

template <typename T>
bool TQueueOnList<T>::is_empty() const noexcept {
  return _list.is_empty();
}

template <typename T>
bool TQueueOnList<T>::empty() const noexcept {
  return _list.is_empty();
}

template <typename T>
size_t TQueueOnList<T>::size() const noexcept {
  return _list.size();
}

template <typename T>
void TQueueOnList<T>::clear() noexcept {
  _list.clear();
}

template <typename T>
void TQueueOnList<T>::swap(TQueueOnList<T>& other) noexcept {
  _list.swap(other._list);
}

template <typename T>
bool TQueueOnList<T>::operator==(const TQueueOnList<T>& other) const {
  return _list == other._list;
}

template <typename T>
bool TQueueOnList<T>::operator!=(const TQueueOnList<T>& other) const {
  return _list != other._list;
}

}  // namespace QueueOnList

#endif  // QUEUEONLISTLIB_QUEUEONLIST_HPP_
