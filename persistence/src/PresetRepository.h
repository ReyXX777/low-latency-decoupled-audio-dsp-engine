#pragma once
#include <string>
#include <vector>
namespace rae {
// Repository contract: persistence is behind this interface, engine never writes SQL directly.
struct PresetRecord { std::string id, userId, name; int sampleRateHz=48000, framesPerBlock=128; float gain=0.8f; };
class PresetRepository {
public:
  virtual ~PresetRepository() = default;
  virtual bool save(const PresetRecord& p) = 0;
  virtual std::vector<PresetRecord> listForUser(const std::string& userId) = 0;
};
} // namespace rae
