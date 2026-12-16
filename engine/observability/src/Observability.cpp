#include "observability/Observability.h"
#include <cmath>
namespace rae {
void Observability::recordEvent(const TelemetryEvent& ev){
  if(ev.kind==TelemetryKind::FAULT_XRUN) stats_.xrun++;
  if(ev.kind==TelemetryKind::TIMING_AND_PEAKS) stats_.callbacks++;
}
void Observability::logTransition(EngineState from, EngineState to){
  lastTransition_ = std::to_string((int)from)+" -> "+std::to_string((int)to);
}
HealthReport Observability::getHealthReport(EngineState state,bool degraded) const {
  HealthReport h; h.state=state; h.xrunCount=stats_.xrun.load(); h.degraded=degraded; h.lastTransition=lastTransition_; return h;
}
TestReport Observability::runOfflineVerification(const std::vector<float>& signal) const {
  TestReport r; r.cases=(int)signal.size(); for(float v: signal) if(std::isfinite(v) && std::abs(v)<=1.0f) r.passed++; r.summary="offline verification: finite+limited check"; return r;
}
} // namespace rae
