cmake_minimum_required(VERSION 3.20)
project(RealtimeAudioEngine CXX C)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

add_library(rae_common INTERFACE)
target_include_directories(rae_common INTERFACE engine/common/include)

add_library(rae_dsp
  engine/dsp_graph/src/DspGraph.cpp
  engine/dsp_graph/src/MixerSynthNode.cpp
  engine/dsp_graph/src/FilterEffectNode.cpp
  engine/dsp_graph/src/ParameterSmoother.cpp)
target_include_directories(rae_dsp PUBLIC engine/dsp_graph/include engine/common/include)
target_link_libraries(rae_dsp PUBLIC rae_common)

add_library(rae_rt_ipc
  engine/rt_ipc/src/RtIpcBridge.cpp)
target_include_directories(rae_rt_ipc PUBLIC engine/rt_ipc/include engine/common/include)
target_link_libraries(rae_rt_ipc PUBLIC rae_common)

add_library(rae_hal
  engine/hal_transport/src/WasapiAlsaTransport.cpp)
target_include_directories(rae_hal PUBLIC engine/hal_transport/include engine/common/include)
target_link_libraries(rae_hal PUBLIC rae_common)

add_library(rae_services
  engine/config_manager/src/ConfigManager.cpp
  engine/security_policy/src/SecurityPolicy.cpp
  engine/observability/src/Observability.cpp)
target_include_directories(rae_services PUBLIC
  engine/config_manager/include engine/security_policy/include engine/observability/include engine/common/include)
target_link_libraries(rae_services PUBLIC rae_common)

add_library(rae_orchestrator
  engine/orchestrator/src/Orchestrator.cpp)
target_include_directories(rae_orchestrator PUBLIC
  engine/orchestrator/include engine/common/include engine/dsp_graph/include engine/rt_ipc/include
  engine/hal_transport/include engine/config_manager/include engine/security_policy/include engine/observability/include)
target_link_libraries(rae_orchestrator PUBLIC rae_dsp rae_rt_ipc rae_hal rae_services)

add_library(rae_embedded_hal
  embedded/firmware_hal/src/hal_dma.c
  embedded/firmware_hal/src/hal_i2s.c
  embedded/firmware_hal/src/hal_hda.c)
target_include_directories(rae_embedded_hal PUBLIC embedded/firmware_hal/include)

add_executable(offline_verification tools/offline_verification/main.cpp)
target_link_libraries(offline_verification PRIVATE rae_orchestrator rae_dsp rae_services)

enable_testing()
add_executable(test_dsp tests/cpp/test_dsp_graph.cpp)
target_link_libraries(test_dsp PRIVATE rae_dsp rae_rt_ipc)
add_test(NAME test_dsp COMMAND test_dsp)
add_executable(test_spsc tests/cpp/test_spsc_ring.cpp)
target_link_libraries(test_spsc PRIVATE rae_rt_ipc)
add_test(NAME test_spsc COMMAND test_spsc)
add_executable(test_orchestrator tests/cpp/test_orchestrator.cpp)
target_link_libraries(test_orchestrator PRIVATE rae_orchestrator)
add_test(NAME test_orchestrator COMMAND test_orchestrator)

find_package(Qt6 COMPONENTS Core Widgets Quick QUIET)
if(Qt6_FOUND)
  add_subdirectory(apps/desktop_hmi)
endif()
