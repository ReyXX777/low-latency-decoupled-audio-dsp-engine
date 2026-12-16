#pragma once
#include "hal_transport/HalTransport.h"
namespace rae {
// Desktop adapter: WASAPI on Windows / ALSA on Linux. Same interface, platform chosen at build time.
// In this portable build it simulates DMA block I/O so the engine runs without hardware.
class WasapiAlsaTransport : public HalTransport {
public:
  std::vector<DeviceInfo> enumerateDevices() override;
  Result configure(const AudioSpec& spec) override;
  Result start() override; Result stop() override;
  IOResult readBlock(float* outBuf, int frames) override;
  IOResult writeBlock(const float* inBuf, int frames) override;
  AudioSpec negotiatedSpec() const override { return spec_; }
private:
  AudioSpec spec_{}; bool streaming_=false; bool exclusiveMode_=false;
};
} // namespace rae
