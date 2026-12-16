# Runbook

## Desktop HMI
cmake -S . -B build && cmake --build build -j && ./build/apps/desktop_hmi/rae_desktop
UI: Start / Stop, preset select, gain/pan/cutoff sliders (smoothed), telemetry panel (xrun, peaks, state).

## Offline verification
./build/tools/offline_verification/offline_verification
Feeds sine sweep + step commands through DspGraph, asserts finite + limited output, prints TestReport.

## Cloud (Go)
cd apps/cloud_service && go run ./cmd/server  # :8080 /health, /presets, /telemetry, /fleet

## Android
Open apps/android_client in Android Studio, run on device/emulator. Bridge uses JNI stub + HTTPS to cloud.

## Embedded
arm-none-eabi-gcc -I embedded/firmware_hal/include -c embedded/firmware_hal/src/hal_dma.c
See hal_dma.h / hal_i2s.h for DMA/I2S init + block write contract. No malloc in ISR path.

## Fault drill
1. Start engine, inject FAULT_XRUN via test_orchestrator.
2. After threshold (5), expect RECOVERING -> DEGRADED_STREAMING with fallback spec (44.1kHz, 256 frames).
3. Check Observability health report: xrun count, degraded flag, last transition.
