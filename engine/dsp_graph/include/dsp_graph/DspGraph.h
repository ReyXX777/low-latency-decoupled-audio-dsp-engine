#pragma once
#include "dsp_graph/DspNode.h"
#include <memory>
#include <vector>
namespace rae {
// Owns nodes + pre-allocated pool. No allocation in processBlock().
class DspGraph {
public:
  DspGraph();
  Result prepare(const AudioSpec& spec, int maxBlock);
  void processBlock(const ProcessContext& ctx, float* const* buffers);
  void swapGraph(std::vector<std::unique_ptr<DspNode>> next); // atomic swap, called off RT thread
  void setDegradedMode(bool on){ degraded_=on; }
  bool degraded() const { return degraded_; }
  void reset();
  void queueSmootherTarget(const ControlCmd& cmd);
  void addNode(std::unique_ptr<DspNode> n){ nodes_.push_back(std::move(n)); }
private:
  std::vector<std::unique_ptr<DspNode>> nodes_;
  std::vector<float> pool_; // pre-allocated scratch
  bool degraded_ = false; AudioSpec spec_{};
};
} // namespace rae
