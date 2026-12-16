#pragma once
#include <atomic>
namespace rae {
// Lock-free-friendly smoother: target written via atomic, stepped only on RT thread.
class ParameterSmoother {
public:
  void init(float initial, float timeMs, int sampleRate);
  void queueTarget(float v) { target_.store(v, std::memory_order_relaxed); }
  float step(); // one sample step toward target
  float value() const { return current_; }
private:
  float current_ = 0, coeff_ = 1.0f;
  std::atomic<float> target_{0};
};
} // namespace rae
