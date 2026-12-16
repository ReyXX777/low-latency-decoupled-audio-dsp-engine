#pragma once
#include "common/Types.h"
#include "common/Result.h"
#include "dsp_graph/DspGraph.h"
#include "rt_ipc/RtIpcBridge.h"
#include "hal_transport/HalTransport.h"
#include "config_manager/ConfigManager.h"
#include "security_policy/SecurityPolicy.h"
#include "observability/Observability.h"
#include <memory>
namespace rae {
// Owns lifecycle + RT callback + fault recovery. Single owner of HAL + DSP + rings.
class EngineOrchestrator {
public:
  EngineOrchestrator(std::unique_ptr<HalTransport> hal, ConfigSnapshot fallback);
  Result initialize(const ConfigSnapshot& cfg);
  Result startStreaming(); // seq 3-10
  Result applyConfig(const ConfigSnapshot& cfg);
  void handleFault(const TelemetryEvent& fault); // seq 22-27
  Result recover();
  void shutdown();
  // RT callback — must never allocate/lock/do I/O. Called by HAL every block.
  void invokeCallback(float* inputBuf, float* outputBuf, int frames); // seq 11-21
  Result stopTransport();
  EngineState state() const { return state_; }
  HealthReport health() const { return observability_.getHealthReport(state_, graph_.degraded()); }
  RtIpcBridge& bridge(){ return bridge_; }
  DspGraph& graph(){ return graph_; }
  Observability& observability(){ return observability_; }
  ConfigSnapshot activeConfig() const { return activeConfig_; }
private:
  void transition(EngineState to);
  void validateFiniteAndLimit(float* buf, int total);
  EngineState state_ = EngineState::UNINITIALIZED;
  RetryPolicy retryPolicy_{3,50};
  ConfigSnapshot activeConfig_{}; ConfigSnapshot fallback_{};
  DspGraph graph_; RtIpcBridge bridge_;
  std::unique_ptr<HalTransport> hal_;
  ConfigManager config_; SecurityPolicy security_; Observability observability_;
  int faultStreak_ = 0;
};
} // namespace rae
