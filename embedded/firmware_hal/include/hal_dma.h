#pragma once
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
// Deterministic DMA HAL: no malloc, no printf in ISR path. Owner = caller.
typedef struct { uint32_t sample_rate_hz; uint16_t channels; uint16_t frames_per_block; uint8_t active; } HalDmaConfig;
int hal_dma_init(const HalDmaConfig* cfg); // 0 ok
int hal_dma_write_block(const float* block, size_t frames); // 0 ok, 1 xrun
int hal_dma_read_block(float* block, size_t frames);
void hal_dma_stop(void);
void hal_dma_zero_buffers(void);
#ifdef __cplusplus
}
#endif
