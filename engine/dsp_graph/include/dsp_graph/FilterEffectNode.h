#pragma once
#include "dsp_graph/DspNode.h"
#include "dsp_graph/ParameterSmoother.h"
namespace rae {
// One biquad low-pass. Coefficients recomputed only in applySmoothedParams().
class FilterEffectNode : public DspNode {
public:
  Result prepare(const AudioSpec& spec, int maxBlock) override;
  void process(const ProcessContext& ctx, float* const* buffers) override;
  void applySmoothedParams() override;
  void setCutoff(float hz){ cutoff_.queueTarget(hz); }
  void setQ(float q){ q_.queueTarget(q); }
private:
  ParameterSmoother cutoff_, q_;
  float b0_=1,b1_=0,b2_=0,a1_=0,a2_=0, z1_=0, z2_=0;
  int sampleRate_=48000;
  void recompute(float cutoff, float q);
};
} // namespace rae
