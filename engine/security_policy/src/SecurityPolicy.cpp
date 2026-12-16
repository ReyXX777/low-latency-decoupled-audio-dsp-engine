#include "security_policy/SecurityPolicy.h"
namespace rae {
bool SecurityPolicy::authorizeCommand(const ControlCmd& cmd, const std::string& callerToken){
  if(callerToken.empty()) return false; // requireAuth
  if(cmd.target!="gain" && cmd.target!="pan" && cmd.target!="cutoff" && cmd.target!="q" && cmd.target!="graph") return false;
  if(cmd.value!=cmd.value) return false; // NaN rejected
  return true;
}
TelemetryEvent SecurityPolicy::sanitizeTelemetry(const TelemetryEvent& ev) const {
  TelemetryEvent out=ev; out.detail.clear(); return out; // redact
}
Result SecurityPolicy::enforceCompliance(const ConfigSnapshot& cfg) const {
  if(cfg.mixerGain<0||cfg.mixerGain>1.5f) return Result::Fail("gain out of compliance range");
  return Result::Ok();
}
} // namespace rae
