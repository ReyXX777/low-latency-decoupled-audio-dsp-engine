#include "rt_ipc/RtIpcBridge.h"
namespace rae {
// Drain is implemented by the non-RT consumer (Orchestrator / HMI) popping in a loop.
// Keeping this TU minimal preserves the lock-free invariant: no blocking here.
} // namespace rae
