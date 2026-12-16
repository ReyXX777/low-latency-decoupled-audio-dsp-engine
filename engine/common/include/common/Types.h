#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

namespace rae {

enum class EngineState { UNINITIALIZED, INITIALIZING, STREAMING, RECOVERING, DEGRADED_STREAMING, FAULTED, STOPPED };
enum class TelemetryKind { TIMING_AND_PEAKS, FAULT_XRUN, STATE_TRANSITION, CONFIG_APPLIED };

struct AudioSpec {
  int sampleRateHz = 48000;
  int channels = 2;
  int framesPerBlock = 128;
  int maxBlock = 512;
  std::string format = "float32";
  bool operator==(const AudioSpec& o) const { return sampleRateHz==o.sampleRateHz && channels==o.channels && framesPerBlock==o.framesPerBlock; }
};
struct ConfigSnapshot {
  int schemaVersion = 1;
  AudioSpec audio{};
  float mixerGain = 0.8f; float mixerPan = 0.0f;
  float filterCutoffHz = 12000.0f; float filterQ = 0.707f;
  float smootherTimeMs = 5.0f;
  int xrunThreshold = 5; int retryBudget = 3; int backoffMs = 50;
  bool degradedMode = false; bool bypassHeavyNodes = false;
  bool requireAuth = true; bool redactTelemetry = true;
};
struct RetryPolicy { int budget = 3; int backoffMs = 50; };
struct ControlCmd { std::string target; float value = 0; uint64_t seq = 0; }; // target: gain|pan|cutoff|q|graph
struct TelemetryEvent { TelemetryKind kind = TelemetryKind::TIMING_AND_PEAKS; float peak = 0; float cpuMs = 0; uint64_t seq = 0; std::string detail; };
struct HealthReport { EngineState state = EngineState::UNINITIALIZED; uint64_t xrunCount = 0; float peak = 0; bool degraded = false; std::string lastTransition; };
struct IOResult { int frames = 0; bool xrun = false; bool ok = true; std::string error; };
struct TestReport { int cases = 0; int passed = 0; std::string summary; };

} // namespace rae
