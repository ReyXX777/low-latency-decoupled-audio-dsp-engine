#include "EngineController.h"
#include "hal_transport/WasapiAlsaTransport.h"
namespace rae {
EngineController::EngineController(QObject* p): QObject(p){
  ConfigSnapshot fallback; fallback.audio={44100,2,256,512,"float32"}; fallback.degradedMode=true;
  engine_=std::make_unique<EngineOrchestrator>(std::make_unique<WasapiAlsaTransport>(), fallback);
  ConfigSnapshot cfg; engine_->initialize(cfg);
}
void EngineController::start(){ engine_->startStreaming(); emit stateChanged(); }
void EngineController::stop(){ engine_->shutdown(); emit stateChanged(); }
void EngineController::setGain(double v){ engine_->bridge().pushCommand({"gain",(float)v,0}); }
void EngineController::setCutoff(double v){ engine_->bridge().pushCommand({"cutoff",(float)v,0}); }
void EngineController::setPan(double v){ engine_->bridge().pushCommand({"pan",(float)v,0}); }
QString EngineController::state() const {
  switch(engine_->state()){ case EngineState::STREAMING: return "STREAMING"; case EngineState::DEGRADED_STREAMING: return "DEGRADED_STREAMING"; case EngineState::FAULTED: return "FAULTED"; default: return "STOPPED"; }
}
} // namespace rae
