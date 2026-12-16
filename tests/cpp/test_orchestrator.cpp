#include "engine_orchestrator/Orchestrator.h"
#include "hal_transport/WasapiAlsaTransport.h"
#include <cassert>
#include <cmath>
int main(){
  using namespace rae;
  ConfigSnapshot fb; fb.audio={44100,2,256,512,"float32"}; fb.degradedMode=true;
  EngineOrchestrator eng(std::make_unique<WasapiAlsaTransport>(), fb);
  ConfigSnapshot cfg; assert(eng.initialize(cfg).ok); assert(eng.startStreaming().ok);
  std::vector<float> in(256,0.2f), out(256,0);
  eng.invokeCallback(in.data(), out.data(), 128);
  for(float v: out) assert(std::isfinite(v) && std::abs(v)<=1.0f);
  // Fault drill: 5 xrun faults -> DEGRADED_STREAMING with fallback spec
  for(int i=0;i<5;++i) eng.handleFault({TelemetryKind::FAULT_XRUN,0,0,0,"FAULT_XRUN"});
  assert(eng.state()==EngineState::DEGRADED_STREAMING);
  assert(eng.activeConfig().audio.sampleRateHz==44100);
  eng.shutdown(); assert(eng.state()==EngineState::STOPPED);
  return 0;
}
