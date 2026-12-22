#ifndef STACKONLISTLIB_STACKONLIST_HPP_
#define STACKONLISTLIB_STACKONLIST_HPP_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>

#include "../ListLib/List.hpp"

namespace StackOnList {

template <typename T>
class TStackOnList {
  List<T> _list;

 public:
  TStackOnList() noexcept = default;
  TStackOnList(std::initializer_list<T> init);
  TStackOnList(const TStackOnList& other) = default;
  TStackOnList(TStackOnList&& other) noexcept = default;
  TStackOnList& operator=(const TStackOnList& other) = default;
  TStackOnList& operator=(TStackOnList&& other) noexcept = default;
  ~TStackOnList() = default;

  void push(const T& val);
  T pop();
  T& top();
  const T& top() const;

  bool is_empty() const noexcept;
  bool empty() const noexcept;
  size_t size() const noexcept;
  void clear() noexcept;
  void swap(TStackOnList& other) noexcept;

  bool operator==(const TStackOnList& other) const;
  bool operator!=(const TStackOnList& other) const;
};

template <typename T>
using Stack = TStackOnList<T>;

template <typename T>
TStackOnList<T>::TStackOnList(std::initializer_list<T> init) {
  for (const T& val : init) {
    push(val);
  }
}

template <typename T>
void TStackOnList<T>::push(const T& val) {
  _list.push_front(val);
}

template <typename T>
T TStackOnList<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("Error pop: stack is empty");
  }
  return _list.pop_front();
}

template <typename T>
T& TStackOnList<T>::top() {
  if (is_empty()) {
    throw std::underflow_error("Error top: stack is empty");
  }
  return _list.front();
}

template <typename T>
const T& TStackOnList<T>::top() const {
  if (is_empty()) {
    throw std::underflow_error("Error top: stack is empty");
  }
  return _list.front();
}

template <typename T>
bool TStackOnList<T>::is_empty() const noexcept {
  return _list.is_empty();
}

template <typename T>
bool TStackOnList<T>::empty() const noexcept {
  return _list.is_empty();
}

template <typename T>
size_t TStackOnList<T>::size() const noexcept {
  return _list.size();
}

template <typename T>
void TStackOnList<T>::clear() noexcept {
  _list.clear();
}

template <typename T>
void TStackOnList<T>::swap(TStackOnList<T>& other) noexcept {
  _list.swap(other._list);
}

template <typename T>
bool TStackOnList<T>::operator==(const TStackOnList<T>& other) const {
  return _list == other._list;
}

template <typename T>
bool TStackOnList<T>::operator!=(const TStackOnList<T>& other) const {
  return _list != other._list;
}

}  // namespace StackOnList

#endif  // STACKONLISTLIB_STACKONLIST_HPP_
