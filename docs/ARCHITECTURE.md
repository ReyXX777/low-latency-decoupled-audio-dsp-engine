# Architecture — Call Hierarchy / Dependency DAG

## Call
```
Control / UI Client
  -> SecurityPolicy.authorizeCommand() / enforceCompliance()
  -> EngineOrchestrator.startStreaming() / applyConfig()
     -> ConfigManager.loadAndValidate() -> migrate() if old schema
     -> Observability.recordEvent(UNINITIALIZED -> INITIALIZING)
     -> DspGraph.prepare(spec, maxBlock)
     -> HalTransport.configure(spec) -> start()
     -> Observability.recordEvent(INITIALIZING -> STREAMING)
     -> RT loop (every callback, 128 frames @ 48kHz):
        HalTransport.readBlock / RtIpcBridge.invokeCallback
        RtIpcBridge.popCommand() -> DspGraph.queueSmootherTarget()
        DspGraph.processBlock(): stepSmoothers + MixerSynth + FilterEffect
        validateFiniteAndLimit() -> HalTransport.writeBlock() to DMA/DAC
        RtIpcBridge.pushTelemetry(timingAndPeaks) -> Observability.recordEvent()
        on FAULT_XRUN: increment counter, if > threshold -> handleFault()
           -> DspGraph.setDegradedMode(true) -> HalTransport.stop()
           -> HalTransport.configure(fallbackSpec) -> start()
           -> Observability.recordEvent(RECOVERING -> DEGRADED_STREAMING)
```

## DAG 
- `engine/common` has zero deps.
- `dsp_graph`, `rt_ipc` depend only on `common`.
- `hal_transport` depends only on `common` (interface) + embedded C HAL via C ABI.
- `config/security/observability` depend only on `common`.
- `orchestrator` depends on all below, nothing depends on it except `apps`.
- `apps` depend on `orchestrator` via EngineController / bridge, never on DSP internals.

## Lifecycles
Init -> Prepare (pre-allocate pools/smoothers, no RT alloc) -> Start -> Stream -> Stop (reverse order) -> Release.
Resources are RAII: SPSC rings, MemoryPool, HAL handle owned by exactly one owner.

## RT guarantees
No malloc / lock / file / network / log I/O inside invokeCallback(). All telemetry is
pushed via lock-free ring and drained on a non-RT thread.
