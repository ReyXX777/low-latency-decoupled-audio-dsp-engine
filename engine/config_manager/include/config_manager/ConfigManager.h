#pragma once
#include "common/Types.h"
#include "common/Result.h"
namespace rae {
class ConfigManager {
public:
  // Loads JSON-ish config: in production parse with nlohmann/json; here explicit mapping keeps deps zero.
  // This method validates schemaVersion + ranges and migrates v0 -> v1.
  Result loadAndValidate(const ConfigSnapshot& raw, ConfigSnapshot& out);
  ConfigSnapshot safeDefaults() const;
  Result migrate(const ConfigSnapshot& raw, int fromVer, ConfigSnapshot& out);
private:
  int schemaVersion_ = 1;
};
} // namespace rae
