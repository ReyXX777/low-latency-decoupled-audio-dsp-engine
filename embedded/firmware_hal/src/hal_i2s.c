#include "hal_i2s.h"
static HalI2sConfig g_i2s;
int hal_i2s_configure(const HalI2sConfig* cfg){ if(!cfg) return -1; if(cfg->sample_rate_hz!=44100 && cfg->sample_rate_hz!=48000 && cfg->sample_rate_hz!=96000) return -2; g_i2s=*cfg; return 0; /* real: I2S/TDM/PDM register + clock tree */ }
