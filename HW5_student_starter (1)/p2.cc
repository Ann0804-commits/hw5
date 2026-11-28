#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <cstddef>
#include <stdexcept>

class Dynarray{
private:
  std::size_t size_=0;
  int* data_=nullptr;
public:
  explicit Dynarray(std::size_t n)
    : size_(n), data_(new int[n]{}) {
  }

  ~Dynarray(){
    delete[] data_;
  }

  Dynarray()=default;

  Dynarray(std::size_t n,int x):Dynarray(n){
    for(std::size_t i=0;i<n;i++){
      data_[i]=x;
    }
  }

  Dynarray(const int* begin,const int* end)
    :Dynarray(static_cast<std::size_t>(end-begin)){
      for(std::size_t i = 0; i < size_; i++){
        data_[i]=begin[i];
      }
    }
  std::size_t size() const {
    return size_;
  }

  bool empty() const{
    if(size_==0){
      return true;
    }else{
      return false;
    }
  }

  int& at(std::size_t i){
    if(i>=size_){
      throw std::out_of_range{
        "Dynarray index out of range!"
      };
    }
    return data_[i];
  }

  const int& at(std::size_t i)const{
    if(i>=size_){
      throw std::out_of_range{
        "Dynarray index out of range!"
      };
    }
    return data_[i];
  }

  Dynarray(const Dynarray& other) : Dynarray(other.size_) {
    for(std::size_t i=0;i<size_;i++){
      data_[i]=other.data_[i];
    }
  }

  Dynarray& operator=(const Dynarray& other) {
  Dynarray copy(other);
  std::swap(size_, copy.size_);
  std::swap(data_, copy.data_);
  return *this;
  }

  Dynarray(Dynarray&& other) noexcept
    : size_(other.size_), data_(other.data_) {
  other.size_ = 0;
  other.data_ = nullptr;
  }

  Dynarray& operator=(Dynarray&& other) noexcept {
  if (this == &other) {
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

#endif // DYNARRAY_HPP
