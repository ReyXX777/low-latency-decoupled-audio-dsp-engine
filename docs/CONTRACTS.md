# Explicit Contracts & Invariants

## EngineOrchestrator
- Pre: config validated, security initialized, HAL not already streaming.
- Post: state in {STREAMING, DEGRADED_STREAMING, FAULTED, STOPPED}; no leaked HAL/DSP handles.
- Invariant: state transitions only through handleFault/recover/shutdown.

## DspGraph.processBlock(ctx, ioBuffers)
- Pre: prepared, buffers non-null, frames <= maxBlock, all params finite.
- Post: output finite, |x| <= 1.0, degraded flag respected (heavy nodes bypassed).
- Invariant: no allocation, no lock.

## HalTransport
- Pre: configure() before start(); writeBlock() only when streaming.
- Post: read/write return IOResult{frames, xrun flag}; xrun increments Observability counter.

## RtIpcBridge (SPSC)
- Pre: single producer / single consumer per ring.
- Post: push returns false when full (drop + count, never block); pop returns false when empty.
- Invariant: capacity is power of two, head/tail atomic, no ABA via sequence discipline.

## SecurityPolicy
- Pre: caller token present if requireAuth.
- Post: unauthorized commands dropped + audited; telemetry sanitized (no tokens/PII).

## ConfigManager
- Pre: raw JSON + schemaVersion.
- Post: ConfigSnapshot with migrated defaults; invalid -> safe defaults + error Result.
