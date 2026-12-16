#pragma once
#include "rt_ipc/SpscRing.h"
#include "common/Types.h"
namespace rae {
// Bridge between non-RT control thread and RT callback. Only SPSC operations.
class RtIpcBridge {
public:
  bool pushCommand(const ControlCmd& c){ return cmdRing_.push(c); }
  bool popCommand(ControlCmd& out){ return cmdRing_.pop(out); }
  bool pushTelemetry(const TelemetryEvent& e){ return telRing_.push(e); }
  bool popTelemetry(TelemetryEvent& out){ return telRing_.pop(out); }
  void drainTelemetryTo(class Observability* obs); // defined in Orchestrator layer, implemented in .cpp via callback
private:
  SpscRing<ControlCmd> cmdRing_{256};
  SpscRing<TelemetryEvent> telRing_{512};
};
} // namespace rae
