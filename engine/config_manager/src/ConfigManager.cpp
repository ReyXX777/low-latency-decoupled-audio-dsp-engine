#include "config_manager/ConfigManager.h"
namespace rae {
ConfigSnapshot ConfigManager::safeDefaults() const { ConfigSnapshot s; s.audio={48000,2,128,512,"float32"}; return s; }
Result ConfigManager::migrate(const ConfigSnapshot& raw,int fromVer,ConfigSnapshot& out){
  out=raw; if(fromVer<1){ out.schemaVersion=1; out.audio.framesPerBlock=128; } return Result::Ok();
}
Result ConfigManager::loadAndValidate(const ConfigSnapshot& raw, ConfigSnapshot& out){
  if(raw.schemaVersion<1) return migrate(raw, raw.schemaVersion, out);
  if(raw.audio.sampleRateHz!=44100 && raw.audio.sampleRateHz!=48000 && raw.audio.sampleRateHz!=96000){
    out=safeDefaults(); return Result::Fail("invalid sampleRate, safe defaults applied");
  }
  if(raw.audio.channels<1||raw.audio.channels>8||raw.audio.framesPerBlock<32||raw.audio.framesPerBlock>1024){
    out=safeDefaults(); return Result::Fail("invalid channels/frames, safe defaults applied");
  }
  out=raw; return Result::Ok();
}
} // namespace rae
