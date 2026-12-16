package com.rae.controller
import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.rae.controller.model.*
import kotlinx.coroutines.flow.*
import kotlinx.coroutines.launch
class EngineViewModel(private val bridge: EngineBridge = EngineBridge()) : ViewModel() {
  private val _state = MutableStateFlow(EngineState.UNINITIALIZED); val state: StateFlow<EngineState> = _state
  private val _presets = MutableStateFlow<List<Preset>>(emptyList()); val presets: StateFlow<List<Preset>> = _presets
  fun start() { if (bridge.nativeStart()) _state.value = EngineState.STREAMING }
  fun stop() { bridge.nativeStop(); _state.value = EngineState.STOPPED }
  fun setGain(v: Float) { bridge.nativePushCommand("gain", v) }
  fun setCutoff(v: Float) { bridge.nativePushCommand("cutoff", v) }
  fun loadPresets() { viewModelScope.launch { _presets.value = bridge.fetchPresets() } }
}
