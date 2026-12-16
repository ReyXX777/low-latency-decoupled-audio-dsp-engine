#pragma once
#include "dsp_graph/DspNode.h"
#include "dsp_graph/ParameterSmoother.h"
namespace rae {
// Mix + synth: sine osc mixed with input, gain/pan smoothed. One job only.
class MixerSynthNode : public DspNode {
public:
  Result prepare(const AudioSpec& spec, int maxBlock) override;
  void process(const ProcessContext& ctx, float* const* buffers) override;
  void applySmoothedParams() override {}
  void setGain(float g){ gain_.queueTarget(g); }
  void setPan(float p){ pan_.queueTarget(p); }
private:
  ParameterSmoother gain_, pan_;
  float phase_ = 0; float phaseInc_ = 0; int sampleRate_ = 48000;
};
} // namespace rae
