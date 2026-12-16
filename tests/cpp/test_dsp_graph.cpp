#include "dsp_graph/DspGraph.h"
#include <cassert>
#include <cmath>
int main(){
  using namespace rae;
  DspGraph g; AudioSpec spec{48000,2,128,512,"float32"};
  assert(g.prepare(spec,512).ok);
  float buf[2][128]={}; float* ptrs[2]={buf[0],buf[1]};
  for(int i=0;i<128;++i) buf[0][i]=buf[1][i]=0.5f;
  ProcessContext ctx{&spec,128,false}; g.processBlock(ctx, ptrs);
  for(int i=0;i<128;++i) assert(std::isfinite(buf[0][i]) && std::abs(buf[0][i])<=1.0f);
  g.queueSmootherTarget({"gain",0.2f,1}); g.processBlock(ctx, ptrs);
  return 0;
}
