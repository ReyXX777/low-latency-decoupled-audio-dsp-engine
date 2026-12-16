#pragma once
#include "common/Types.h"
#include "common/Result.h"
namespace rae {
struct ProcessContext { const AudioSpec* spec = nullptr; int frames = 0; bool degraded = false; };
// Single responsibility: one node = one DSP job. No allocation in process().
class DspNode {
public:
  virtual ~DspNode() = default;
  virtual Result prepare(const AudioSpec& spec, int maxBlock) = 0;
  virtual void process(const ProcessContext& ctx, float* const* buffers) = 0; // buffers[channels]
  virtual void applySmoothedParams() = 0;
};
} // namespace rae
