package com.rae.legacy;
public interface LegacyEngine { boolean startEngine(int sampleRate, int frames); void stopEngine(); void setGain(float gain); void setCutoff(float hz); }
