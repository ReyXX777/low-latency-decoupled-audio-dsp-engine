package com.rae.controller.model
enum class EngineState { UNINITIALIZED, INITIALIZING, STREAMING, RECOVERING, DEGRADED_STREAMING, FAULTED, STOPPED }
data class Preset(val id:String, val name:String, val sampleRateHz:Int, val framesPerBlock:Int, val gain:Float)
data class Telemetry(val peak:Float, val xrunCount:Long, val state:EngineState)
