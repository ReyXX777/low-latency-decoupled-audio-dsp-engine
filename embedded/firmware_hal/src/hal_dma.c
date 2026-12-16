#include "hal_dma.h"
#include <string.h>
static HalDmaConfig g_cfg; static float g_dma_buf[2*1024]; static volatile uint32_t g_xrun;
int hal_dma_init(const HalDmaConfig* cfg){ if(!cfg) return -1; g_cfg=*cfg; memset(g_dma_buf,0,sizeof(g_dma_buf)); g_xrun=0; return 0; }
int hal_dma_write_block(const float* block, size_t frames){
  if(!g_cfg.active) return -1;
  size_t total = frames * g_cfg.channels; if(total>sizeof(g_dma_buf)/sizeof(float)) { g_xrun++; return 1; }
  // Real impl: DMA descriptor + I2S/TDM/PDM/HDA register write. Here: bounded copy = deterministic.
  for(size_t i=0;i<total;i++){ float v=block[i]; if(v!=v) v=0; if(v>1.0f) v=1.0f; if(v<-1.0f) v=-1.0f; g_dma_buf[i]=v; }
  return 0;
}
int hal_dma_read_block(float* block, size_t frames){ if(!block) return -1; size_t total=frames*g_cfg.channels; memset(block,0,total*sizeof(float)); return 0; }
void hal_dma_stop(void){ g_cfg.active=0; hal_dma_zero_buffers(); }
void hal_dma_zero_buffers(void){ memset(g_dma_buf,0,sizeof(g_dma_buf)); }
