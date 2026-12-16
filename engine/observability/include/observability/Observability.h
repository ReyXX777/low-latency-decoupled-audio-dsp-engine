#pragma once
#include "common/Types.h"
#include <atomic>
namespace rae {
struct AtomicCounters { std::atomic<uint64_t> xrun{0}; std::atomic<uint64_t> callbacks{0}; std::atomic<uint64_t> commands{0}; };
class Observability {
public:
  void recordEvent(const TelemetryEvent& ev);
  void logTransition(EngineState from, EngineState to);
  HealthReport getHealthReport(EngineState state, bool degraded) const;
  TestReport runOfflineVerification(const std::vector<float>& signal) const; // CI harness entry
  uint64_t xrunCount() const { return stats_.xrun.load(); }
  void incrementXrun(){ stats_.xrun++; }
private:
  AtomicCounters stats_; std::string lastTransition_;
};
} // namespace rae
