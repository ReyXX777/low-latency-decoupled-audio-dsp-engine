#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t sample_rate_hz; uint8_t bits; uint8_t mode; /*0=I2S 1=TDM 2=PDM*/ } HalI2sConfig;
int hal_i2s_configure(const HalI2sConfig* cfg);
int hal_hda_configure(uint32_t sample_rate_hz);
#ifdef __cplusplus
}
#endif
