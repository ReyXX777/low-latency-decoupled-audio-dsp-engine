#pragma once
#include <atomic>
#include <vector>
namespace rae {
// Single-producer / single-consumer lock-free ring. Power-of-two capacity, no locks, no alloc after init.
template<typename T>
class SpscRing {
public:
  explicit SpscRing(size_t capacity=1024){ size_t c=1; while(c<capacity) c<<=1; cap_=c; mask_=c-1; buf_.resize(c); }
  bool push(const T& v){ size_t w=write_.load(std::memory_order_relaxed); size_t r=read_.load(std::memory_order_acquire); if(w-r>=cap_) return false; buf_[w&mask_]=v; write_.store(w+1, std::memory_order_release); return true; }
  bool pop(T& out){ size_t r=read_.load(std::memory_order_relaxed); size_t w=write_.load(std::memory_order_acquire); if(r==w) return false; out=buf_[r&mask_]; read_.store(r+1, std::memory_order_release); return true; }
  bool empty() const { return read_.load(std::memory_order_acquire)==write_.load(std::memory_order_acquire); }
private:
  std::vector<T> buf_; size_t cap_=0, mask_=0;
  alignas(64) std::atomic<size_t> write_{0}; alignas(64) std::atomic<size_t> read_{0};
};
} // namespace rae
