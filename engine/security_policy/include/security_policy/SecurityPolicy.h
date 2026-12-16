#pragma once
#include "common/Types.h"
#include "common/Result.h"
namespace rae {
class SecurityPolicy {
public:
  bool authorizeCommand(const ControlCmd& cmd, const std::string& callerToken);
  TelemetryEvent sanitizeTelemetry(const TelemetryEvent& ev) const; // strips detail/PII
  Result enforceCompliance(const ConfigSnapshot& cfg) const;
};
} // namespace rae
