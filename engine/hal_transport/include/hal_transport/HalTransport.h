#pragma once
#include "common/Types.h"
#include "common/Result.h"
#include <vector>
namespace rae {
struct DeviceInfo { std::string id; std::string name; bool isInput=false; };
class HalTransport {
public:
  virtual ~HalTransport() = default;
  virtual std::vector<DeviceInfo> enumerateDevices() = 0;
  virtual Result configure(const AudioSpec& spec) = 0;
  virtual Result start() = 0;
  virtual Result stop() = 0;
  virtual IOResult readBlock(float* outBuf, int frames) = 0;
  virtual IOResult writeBlock(const float* inBuf, int frames) = 0;
  virtual AudioSpec negotiatedSpec() const = 0;
};
} // namespace rae
