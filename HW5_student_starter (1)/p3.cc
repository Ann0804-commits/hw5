#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <ostream>

// Problem 3 (Dynamic Array 2.0) builds on your Problem 2 Dynarray.
// Start from your finished p2.cc, then add everything required by the
// handout:
//   - public type alias members (size_type, value_type, pointer, reference,
//     const_pointer, const_reference)
//   - subscript operator a[i] (like at(i), but no bounds checking)
//   - the six relational operators (lexicographical comparison,
//     no loops/recursions allowed)
//   - operator<< printing "[e1, e2, ...]"
class Dynarray
{
public:
  using size_type = std::size_t;
  using value_type = int;
  using pointer = value_type*;
  using reference = value_type&;
  using const_pointer = const value_type*;
  using const_reference = const value_type&;
  
private:
  size_type size_ = 0;
  pointer data_ = nullptr;

public:
  explicit Dynarray(size_type n)
    : size_(n), data_(new value_type[n]{}) {
  }

  ~Dynarray(){
    delete[] data_;
  }

  Dynarray() = default;

  Dynarray(size_type n, value_type x) : Dynarray(n){
    for (size_type i = 0; i < n; i++){
      data_[i] = x;
    }
  }

  Dynarray(const_pointer begin, const_pointer end)
      : Dynarray(static_cast<size_type>(end - begin)){
    for (size_type i = 0; i < size_; i++){
      data_[i] = begin[i];
    }
  }
  size_type size() const{
    return size_;
  }

  bool empty() const{
    if (size_ == 0){
      return true;
    }else{
      return false;
    }
  }

  reference at(size_type i){
    if (i >= size_){
      throw std::out_of_range{
          "Dynarray index out of range!"};
    }
    return data_[i];
  }

  const_reference at(size_type i) const{
    if (i >= size_){
      throw std::out_of_range{
          "Dynarray index out of range!"};
    }
    return data_[i];
  }

  reference operator[](size_type i){
    return data_[i];
  }

  const_reference operator[](size_type i)const{
    return data_[i];
  }

  bool operator<(const Dynarray& other) const{
  if (empty() || other.empty()){
    return empty() && !other.empty();
  }
  return std::lexicographical_compare(
      data_, data_ + size_,
      other.data_, other.data_ + other.size_);
  }

  bool operator==(const Dynarray& other) const{
  if (size_ != other.size_){
    return false;
  }
  if (empty()){
    return true;
  }
  return std::equal(data_, data_ + size_, other.data_);
  }

  bool operator<=(const Dynarray& other) const{
    return !(other < *this);
  }

  bool operator>(const Dynarray& other) const{
    return other < *this;
  }

  bool operator>=(const Dynarray& other) const{
    return !(*this < other);
  }

  bool operator!=(const Dynarray& other) const{
    return !(*this == other);
  }

  Dynarray(const Dynarray &other) : Dynarray(other.size_){
    for (size_type i = 0; i < size_; i++){
      data_[i] = other.data_[i];
    }
  }

  Dynarray &operator=(const Dynarray &other){
    Dynarray copy(other);
    std::swap(size_, copy.size_);
    std::swap(data_, copy.data_);
    return *this;
  }

  Dynarray(Dynarray &&other) noexcept
      : size_(other.size_), data_(other.data_){
    other.size_ = 0;
    other.data_ = nullptr;
  }

  Dynarray &operator=(Dynarray &&other) noexcept{
    if (this == &other){
      return *this;
    }
    delete[] data_;
    size_ = other.size_;
    data_ = other.data_;
    other.size_ = 0;
    other.data_ = nullptr;
    return *this;
  }
};

inline std::ostream& operator<<(std::ostream& out, const Dynarray& a){
  out << '[';
  for (Dynarray::size_type i = 0; i < a.size(); ++i){
    if (i > 0){
      out << ", ";
    }
    out << a[i];
  }
  out << ']';
  return out;
};

#endif // DYNARRAY_HPP
