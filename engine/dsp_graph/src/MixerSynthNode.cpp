#include "dsp_graph/MixerSynthNode.h"
#include <cmath>
namespace rae {
Result MixerSynthNode::prepare(const AudioSpec& spec, int){
  sampleRate_=spec.sampleRateHz; gain_.init(0.8f,5.0f,sampleRate_); pan_.init(0.0f,5.0f,sampleRate_); phase_=0; phaseInc_=2.0f*3.14159265f*440.0f/sampleRate_; return Result::Ok();
}
void MixerSynthNode::process(const ProcessContext& ctx, float* const* buffers){
  for(int n=0;n<ctx.frames;++n){
    float g=gain_.step(); float p=pan_.step();
    float osc=std::sin(phase_); phase_+=phaseInc_; if(phase_>2*3.14159265f) phase_-=2*3.14159265f;
    for(int ch=0;ch<2 && buffers[ch];++ch){
      float panGain = (ch==0)? (1.0f-p)*0.5f+0.5f : (1.0f+p)*0.5f+0.5f;
      buffers[ch][n] = buffers[ch][n]*0.5f + osc*g*panGain*0.5f;
    }
  }
}
} // namespace rae
