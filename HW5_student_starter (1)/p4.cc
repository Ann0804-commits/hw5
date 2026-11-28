#ifndef SMART_POINTERS_HPP
#define SMART_POINTERS_HPP 1

#include <cstddef>
#include <utility>

// Problem 4 (Smart Pointers): implement UniquePtr<T> and SharedPtr<T>.
// See the handout for the full requirements:
//
// UniquePtr<T>: exclusive ownership.
//   - default ctor (owns nothing), ctor from T*, destructor deletes
//   - copy ctor/assignment = delete; move ctor/assignment noexcept,
//     self-assignment safe, source becomes "null"
//   - *p, *cp (const), p->, explicit operator bool, get()
//   - reset(T* = nullptr), release()
//
// SharedPtr<T>: shared ownership via reference counting.
//   - default ctor (owns nothing), ctor from T* (count starts at 1)
//   - copy ctor/assignment increment the counter; copy-assignment must be
//     self-assignment safe (increment before decrement!)
//   - move ctor/assignment steal the pointer (noexcept), source becomes empty
//   - destructor decrements; destroys the object exactly once at zero
//   - *p, p->, explicit operator bool, get(), use_count()
//
// Do NOT include <memory>.

template <typename T>
class UniquePtr {
private:
  T* ptr_ = nullptr;

public:
  UniquePtr() = default;
  explicit UniquePtr(T* ptr) : ptr_(ptr) {}
  ~UniquePtr() {
    delete ptr_;
  }

  UniquePtr(const UniquePtr&) = delete;
  UniquePtr& operator=(const UniquePtr&) = delete;
  UniquePtr(UniquePtr&& other) noexcept : ptr_(other.release()) {}

  UniquePtr& operator=(UniquePtr&& other) noexcept {
    if (this != &other) {
      reset(other.release());
    }
    return *this;
  }

  T& operator*() {
    return *ptr_;
  }

  const T& operator*() const {
    return *ptr_;
  }

  T* operator->() {
    return ptr_;
  }

  const T* operator->() const {
    return ptr_;
  }

  explicit operator bool() const {
    return ptr_ != nullptr;
  }

  T* get() const {
    return ptr_;
  }

  void reset(T* ptr = nullptr) noexcept {
    if (ptr != ptr_) {
      delete ptr_;
      ptr_ = ptr;
    }
  }

  T* release() noexcept {
    T* old = ptr_;
    ptr_ = nullptr;
    return old;
  }
};

template <typename T>
class SharedPtr {
private:
  struct ControlBlock {
    T* ptr;
    std::size_t count;
  };
  ControlBlock* block_ = nullptr;
  void release_current() noexcept {
    if (block_ != nullptr) {
      --block_->count;
      if (block_->count == 0) {
        delete block_->ptr;
        delete block_;
      }
    }
  }

public:
  SharedPtr() = default;
  explicit SharedPtr(T* ptr) {
    if (ptr != nullptr) {
      try {
        block_ = new ControlBlock{ptr, 1};
      } catch (...) {
        delete ptr;
        throw;
      }
    }
  }

  ~SharedPtr() {
    release_current();
  }

  SharedPtr(const SharedPtr& other) : block_(other.block_) {
    if (block_ != nullptr) {
      ++block_->count;
    }
  }

  SharedPtr& operator=(const SharedPtr& other) {
    ControlBlock* new_block = other.block_;
    if (new_block != nullptr) {
      ++new_block->count;
    }
    release_current();
    block_ = new_block;
    return *this;
  }

  SharedPtr(SharedPtr&& other) noexcept : block_(other.block_) {
    other.block_ = nullptr;
  }

  SharedPtr& operator=(SharedPtr&& other) noexcept {
    if (this != &other) {
      ControlBlock* new_block = other.block_;
      other.block_ = nullptr;
      release_current();
      block_ = new_block;
    }
    return *this;
  }

  T& operator*() {
    return *get();
  }

  const T& operator*() const {
    return *get();
  }

  T* operator->() {
    return get();
  }

  const T* operator->() const {
    return get();
  }

  explicit operator bool() const {
    return block_ != nullptr;
  }

  T* get() const {
    return block_ == nullptr ? nullptr : block_->ptr;
  }

  std::size_t use_count() const {
    return block_ == nullptr ? 0 : block_->count;
  }
};

#endif // SMART_POINTERS_HPP
