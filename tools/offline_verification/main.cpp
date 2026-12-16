#include "engine_orchestrator/Orchestrator.h"
#include "hal_transport/WasapiAlsaTransport.h"
#include <cmath>
#include <iostream>
// CI offline signal-verification harness: sine sweep + step commands, no hardware.
int main(){
  using namespace rae;
  ConfigSnapshot fallback; fallback.audio={44100,2,256,512,"float32"}; fallback.degradedMode=true;
  EngineOrchestrator eng(std::make_unique<WasapiAlsaTransport>(), fallback);
  ConfigSnapshot cfg; eng.initialize(cfg); eng.startStreaming();
  std::vector<float> in(256,0), out(256,0);
  for(int i=0;i<256;++i) in[i]=std::sin(i*0.1f)*0.5f;
  eng.bridge().pushCommand({"gain",0.8f,1});
  eng.invokeCallback(in.data(), out.data(), 128);
  bool finite=true; float peak=0; for(float v: out){ if(!std::isfinite(v)) finite=false; peak=std::max(peak,std::abs(v)); }
  auto rep=eng.observability().runOfflineVerification(out);
  std::cout<<"offline_verification finite="<<finite<<" peak="<<peak<<" passed="<<rep.passed<<"/"<<rep.cases<<" state="<<(int)eng.state()<<"\n";
  eng.shutdown();
  return finite && peak<=1.0f ? 0 : 1;
}
