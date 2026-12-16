package com.rae.legacy;
// Backward-compatible adapter: old SDK/plugin API -> new EngineOrchestrator via JNI.
// Single responsibility: translate legacy calls, never duplicate DSP logic.
public class LegacyEngineAdapter implements LegacyEngine {
  static { try { System.loadLibrary("rae_engine"); } catch (Throwable ignored) {} }
  private native boolean nativeStart(int sampleRate, int frames);
  private native void nativeStop();
  private native void nativeSetParam(String target, float value);

  @Override public boolean startEngine(int sampleRate, int frames) { return nativeStart(sampleRate, frames); }
  @Override public void stopEngine() { nativeStop(); }
  @Override public void setGain(float gain) { nativeSetParam("gain", gain); }
  @Override public void setCutoff(float hz) { nativeSetParam("cutoff", hz); }
}
