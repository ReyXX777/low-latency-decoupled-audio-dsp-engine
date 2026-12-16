add_library(rae_embedded_hal STATIC src/hal_dma.c src/hal_i2s.c src/hal_hda.c)
target_include_directories(rae_embedded_hal PUBLIC include)
