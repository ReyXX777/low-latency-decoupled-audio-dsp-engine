#include "dsp_graph/ParameterSmoother.h"
#include <cmath>
namespace rae {
void ParameterSmoother::init(float initial, float timeMs, int sampleRate){
  current_=initial; target_.store(initial);
  float tau = std::max(0.001f, timeMs/1000.0f);
  coeff_ = 1.0f - std::exp(-1.0f/(tau*sampleRate));
}
float ParameterSmoother::step(){
  float t = target_.load(std::memory_order_relaxed);
  current_ += (t-current_)*coeff_;
  return current_;
}
} // namespace rae
