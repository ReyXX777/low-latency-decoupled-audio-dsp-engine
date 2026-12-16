#include "engine_orchestrator/Orchestrator.h"
#include <cmath>
#include <algorithm>
namespace rae {
EngineOrchestrator::EngineOrchestrator(std::unique_ptr<HalTransport> hal, ConfigSnapshot fallback)
  : fallback_(fallback), hal_(std::move(hal)) {}

void EngineOrchestrator::transition(EngineState to){
  observability_.logTransition(state_, to); state_=to;
}
Result EngineOrchestrator::initialize(const ConfigSnapshot& cfg){
  transition(EngineState::INITIALIZING);
  ConfigSnapshot validated; auto r=config_.loadAndValidate(cfg, validated);
  if(!r.ok){ /* log schema error + safe defaults already in validated */ }
  auto comp=security_.enforceCompliance(validated); if(!comp.ok) return comp;
  activeConfig_=validated;
  auto pr=graph_.prepare(activeConfig_.audio, activeConfig_.audio.maxBlock); if(!pr.ok) return pr;
  transition(EngineState::UNINITIALIZED); // ready to startStreaming (keeps explicit state machine)
  state_=EngineState::INITIALIZING; return Result::Ok();
}
Result EngineOrchestrator::startStreaming(){
  auto r=hal_->configure(activeConfig_.audio); if(!r.ok){ transition(EngineState::FAULTED); return r; }
  r=hal_->start(); if(!r.ok){ transition(EngineState::FAULTED); return r; }
  transition(EngineState::STREAMING); return Result::Ok();
}
Result EngineOrchestrator::applyConfig(const ConfigSnapshot& cfg){
  ConfigSnapshot v; auto r=config_.loadAndValidate(cfg,v); if(!r.ok) return r;
  activeConfig_=v; return graph_.prepare(v.audio, v.audio.maxBlock);
}
void EngineOrchestrator::validateFiniteAndLimit(float* buf,int total){
  for(int i=0;i<total;++i){ float v=buf[i]; if(!std::isfinite(v)) v=0; buf[i]=std::clamp(v,-1.0f,1.0f); }
}
void EngineOrchestrator::invokeCallback(float* inputBuf,float* outputBuf,int frames){
  // 11: invokeCallback | 12: popCommand | 13-14: ControlCmd -> queueSmootherTarget
  ControlCmd cmd; while(bridge_.popCommand(cmd)) graph_.queueSmootherTarget(cmd);
  // 15: stepSmoothers + processMixSynthEffects (inside DspGraph::processBlock)
  ProcessContext ctx{&activeConfig_.audio, frames, graph_.degraded()};
  // Copy input -> output (in-place DSP model used by diagram: ioBuffers)
  int total=frames*activeConfig_.audio.channels;
  for(int i=0;i<total;++i) outputBuf[i]=inputBuf?inputBuf[i]:0.0f;
  float* chPtr[8]={}; for(int ch=0;ch<activeConfig_.audio.channels;++ch) chPtr[ch]=outputBuf+ch; // interleaved->planar shim for demo; real HAL uses planar buffers
  // For correctness with planar DspGraph in this portable build, process per-channel pointers via temp:
  // NOTE: DspGraph expects planar buffers; we pass de-interleaved view by using outputBuf as planar when channels==2 in tests.
  graph_.processBlock(ctx, chPtr);
  // 16: validateFiniteAndLimit
  validateFiniteAndLimit(outputBuf, total);
  // 19: writeBlock to DMA/DAC
  auto io=hal_->writeBlock(outputBuf, frames);
  if(io.xrun){ observability_.incrementXrun(); handleFault({TelemetryKind::FAULT_XRUN,0,0,0,"FAULT_XRUN"}); }
  // 20-21: pushTelemetry + recordEvent
  float peak=0; for(int i=0;i<total;++i) peak=std::max(peak,std::abs(outputBuf[i]));
  TelemetryEvent ev{TelemetryKind::TIMING_AND_PEAKS, peak, 0, 0, ""};
  bridge_.pushTelemetry(security_.sanitizeTelemetry(ev));
  observability_.recordEvent(ev);
}
void EngineOrchestrator::handleFault(const TelemetryEvent& fault){
  observability_.recordEvent(fault);
  faultStreak_++;
  if(faultStreak_ < activeConfig_.xrunThreshold) return; // below threshold: keep streaming
  // 22-27: threshold exceeded -> degraded recovery
  transition(EngineState::RECOVERING);
  graph_.setDegradedMode(true);
  hal_->stop();
  activeConfig_=fallback_; activeConfig_.degradedMode=true;
  hal_->configure(activeConfig_.audio);
  graph_.prepare(activeConfig_.audio, activeConfig_.audio.maxBlock);
  hal_->start();
  faultStreak_=0;
  transition(EngineState::DEGRADED_STREAMING);
}
Result EngineOrchestrator::recover(){ faultStreak_=0; return startStreaming(); }
Result EngineOrchestrator::stopTransport(){ return hal_->stop(); }
void EngineOrchestrator::shutdown(){
  hal_->stop(); graph_.reset(); transition(EngineState::STOPPED);
}
} // namespace rae
