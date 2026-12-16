#include "hal_transport/WasapiAlsaTransport.h"
#include <cmath>
namespace rae {
std::vector<DeviceInfo> WasapiAlsaTransport::enumerateDevices(){
  return {{"default-out","Default Output",false},{"default-in","Default Input",true}};
}
Result WasapiAlsaTransport::configure(const AudioSpec& spec){
  if(spec.sampleRateHz!=44100 && spec.sampleRateHz!=48000 && spec.sampleRateHz!=96000) return Result::Fail("unsupported sample rate");
  spec_=spec; return Result::Ok();
}
Result WasapiAlsaTransport::start(){ if(streaming_) return Result::Fail("already streaming"); streaming_=true; return Result::Ok(); }
Result WasapiAlsaTransport::stop(){ streaming_=false; return Result::Ok(); }
IOResult WasapiAlsaTransport::readBlock(float* outBuf,int frames){
  if(!streaming_) return {0,false,false,"not streaming"};
  for(int i=0;i<frames*spec_.channels;++i) outBuf[i]=0.0f; // silence / internal source in degraded mode
  return {frames,false,true,""};
}
IOResult WasapiAlsaTransport::writeBlock(const float* inBuf,int frames){
  if(!streaming_) return {0,false,false,"not streaming"};
  (void)inBuf; return {frames,false,true,""}; // real impl: DMA / DAC write via embedded HAL
}
} // namespace rae
