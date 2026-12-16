#include "dsp_graph/FilterEffectNode.h"
#include <cmath>
namespace rae {
Result FilterEffectNode::prepare(const AudioSpec& spec,int){
  sampleRate_=spec.sampleRateHz; cutoff_.init(12000,5,sampleRate_); q_.init(0.707f,5,sampleRate_); recompute(12000,0.707f); return Result::Ok();
}
void FilterEffectNode::recompute(float cutoff,float q){
  float w=2*3.14159265f*std::max(20.0f,cutoff)/sampleRate_; float alpha=std::sin(w)/(2*std::max(0.1f,q)); float cw=std::cos(w);
  float a0=1+alpha; b0_=((1-cw)/2)/a0; b1_=(1-cw)/a0; b2_=b0_; a1_=(-2*cw)/a0; a2_=(1-alpha)/a0;
}
void FilterEffectNode::applySmoothedParams(){ recompute(cutoff_.value(), q_.value()); }
void FilterEffectNode::process(const ProcessContext& ctx, float* const* buffers){
  // Step smoothers once per block for coeff stability, then per-sample filter.
  float c=cutoff_.step(); float q=q_.step(); (void)c; (void)q;
  for(int ch=0;ch<2 && buffers[ch];++ch){
    float zz1=z1_, zz2=z2_;
    for(int n=0;n<ctx.frames;++n){ float x=buffers[ch][n]; float y=b0_*x + b1_*zz1 + b2_*zz2 - a1_*zz1 - a2_*zz2; zz2=zz1; zz1=y; buffers[ch][n]=y; }
    z1_=zz1; z2_=zz2;
  }
}
} // namespace rae
