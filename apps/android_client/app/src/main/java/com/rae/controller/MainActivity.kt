package com.rae.controller
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.lifecycle.viewmodel.compose.viewModel
class MainActivity : ComponentActivity() {
  override fun onCreate(savedInstanceState: Bundle?) {
    super.onCreate(savedInstanceState)
    setContent {
      val vm: EngineViewModel = viewModel(); val state by vm.state.collectAsState(); val presets by vm.presets.collectAsState()
      Column(Modifier.padding(16.dp)) {
        Text("Realtime Audio Engine — Android Controller", style = MaterialTheme.typography.headlineSmall)
        Text("State: $state")
        Row { Button(onClick = { vm.start() }) { Text("Start") }; Spacer(Modifier.width(8.dp)); Button(onClick = { vm.stop() }) { Text("Stop") } }
        Button(onClick = { vm.loadPresets() }) { Text("Load Presets (Cloud)") }
        presets.forEach { Text("${it.name} — ${it.sampleRateHz} Hz / ${it.framesPerBlock} frames") }
        var gain by remember { mutableStateOf(0.8f) }
        Slider(value = gain, onValueChange = { gain = it; vm.setGain(it) })
        Text("Gain: $gain")
      }
    }
  }
}
