package com.rae.legacy;
import java.util.*;
// Legacy preset bridge: old preset format -> new ConfigSnapshot JSON (via cloud / SQL).
public class LegacyPresetBridge {
  public static Map<String,Object> migrate(Map<String,Object> oldPreset) {
    Map<String,Object> out = new LinkedHashMap<>(oldPreset);
    out.putIfAbsent("schemaVersion", 1);
    out.putIfAbsent("sampleRateHz", 48000);
    out.putIfAbsent("framesPerBlock", 128);
    return out;
  }
}
