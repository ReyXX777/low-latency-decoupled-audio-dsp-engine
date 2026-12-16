# Realtime Audio Engine


# Description: C++/C/Qt/QML/Kotlin/Java/Go/SQL real-time audio engine: lock-free DSP, HAL/DMA, orchestrator, HMI, Android, cloud, persistence, security and observability for fault-tolerant streaming.

## What it does
Control/UI -> SecurityPolicy -> EngineOrchestrator -> HalTransport / DspGraph / RtIpcBridge -> Observability.
Start is authorized, config is validated, DSP graph is pre-allocated, HAL is negotiated,
then every audio callback (e.g. 128 frames @ 48000 Hz) pops lock-free commands, smooths
parameters, runs mix/synth/effects, validates finite + limits output, writes the block to
DMA/DAC, and pushes timing/peak telemetry. On sustained xrun/fault the engine enters
DEGRADED_STREAMING via a fallback spec instead of dropping.

##  tree 
```
apps/                  Layer 4 — entrypoints, only depend downward
  desktop_hmi/         C++ & Qt Widgets/QML — control UI, session, telemetry viz
  android_client/      Kotlin — mobile control, presets, triggers, native bridge
  cloud_service/       Go — preset/config distribution, telemetry ingest, fleet/auth
engine/                Layer 3..1 — orchestrator + services + domain
  orchestrator/        Layer 3 — lifecycle state machine, RT callback, recovery
  hal_transport/       Layer 2 — HalTransport interface + WASAPI/ALSA adapter
  config_manager/      Layer 2 — load/validate/migrate ConfigSnapshot
  security_policy/     Layer 2 — authorize, sanitize, compliance gate
  observability/       Layer 2 — counters, events, health, offline verification
  dsp_graph/           Layer 1 — DspGraph, DspNode, MixerSynth, FilterEffect, smoother
  rt_ipc/              Layer 1 — SPSC lock-free rings, RtIpcBridge
  common/              Layer 0 — Types, Result, no dependencies
embedded/              Layer 0 — C firmware HAL: DMA / I2S / TDM / PDM / HDA glue
legacy/                Adapter — Java legacy SDK/plugin/API bridges
persistence/           Layer 2 — SQL schema, migrations, queries, repository contract
tools/                 Offline signal-verification harness
config/                Explicit config over hardcoding (no magic numbers in logic)
tests/                 Unit + integration tests
docs/                  Architecture, contracts, runbook
```


## Quick start
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/tools/offline_verification/offline_verification
./build/apps/desktop_hmi/rae_desktop   # if Qt6 found
# Cloud (Go)
cd apps/cloud_service && go run ./cmd/server
# Android: open apps/android_client in Android Studio
# Embedded: build embedded/firmware_hal with arm-none-eabi-gcc (see docs/RUNBOOK.md)
```

## Config
Edit `config/engine.json`. Fallback is `config/fallback.json`. Schema in `config/schema.json`.
No tunable lives hardcoded in DSP/orchestrator — everything flows via ConfigSnapshot.

## Tests
```bash
ctest --test-dir build --output-on-failure
cd apps/cloud_service && go test ./...
```

## Invariants (fail fast)
- RT callback never allocates, locks, or does I/O. Only SPSC pop/push + pre-allocated DSP.
- All output is finite and hard-limited to [-1, 1] before DMA write.
- Config is validated + migrated before any HAL start; invalid -> safe defaults + logged error.
- State transitions only via Orchestrator: UNINITIALIZED -> INITIALIZING -> STREAMING
  -> RECOVERING -> DEGRADED_STREAMING / FAULTED -> STOPPED.
- Telemetry is sanitized before leaving the engine (SecurityPolicy).
