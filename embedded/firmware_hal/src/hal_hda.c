#include "hal_i2s.h"
int hal_hda_configure(uint32_t sr){ if(sr!=44100 && sr!=48000 && sr!=96000) return -2; return 0; /* real: HDA verb + DMA stream setup */ }
