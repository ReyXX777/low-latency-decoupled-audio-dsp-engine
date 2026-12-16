#include "dsp_graph/DspGraph.h"
#include "dsp_graph/MixerSynthNode.h"
#include "dsp_graph/FilterEffectNode.h"
#include <algorithm>
namespace rae {
DspGraph::DspGraph(){}
Result DspGraph::prepare(const AudioSpec& spec,int maxBlock){
  spec_=spec; pool_.assign((size_t)spec.channels*maxBlock, 0.0f);
  if(nodes_.empty()){ addNode(std::make_unique<MixerSynthNode>()); addNode(std::make_unique<FilterEffectNode>()); }
  for(auto& n: nodes_){ auto r=n->prepare(spec,maxBlock); if(!r.ok) return r; }
  return Result::Ok();
}
void DspGraph::processBlock(const ProcessContext& ctx, float* const* buffers){
  for(auto& n: nodes_){
    if(degraded_ && dynamic_cast<FilterEffectNode*>(n.get())) continue; // bypass heavy node in degraded mode
    n->applySmoothedParams(); n->process(ctx, buffers);
  }
}
void DspGraph::swapGraph(std::vector<std::unique_ptr<DspNode>> next){ nodes_=std::move(next); }
void DspGraph::reset(){ nodes_.clear(); degraded_=false; std::fill(pool_.begin(), pool_.end(), 0.0f); }
void DspGraph::queueSmootherTarget(const ControlCmd& cmd){
  for(auto& n: nodes_){
    if(auto* m=dynamic_cast<MixerSynthNode*>(n.get())){ if(cmd.target=="gain") m->setGain(cmd.value); if(cmd.target=="pan") m->setPan(cmd.value); }
    if(auto* f=dynamic_cast<FilterEffectNode*>(n.get())){ if(cmd.target=="cutoff") f->setCutoff(cmd.value); if(cmd.target=="q") f->setQ(cmd.value); }
  }
}
} // namespace rae
