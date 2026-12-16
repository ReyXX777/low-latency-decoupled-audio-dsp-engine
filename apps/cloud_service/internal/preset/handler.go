package preset

import (
  "encoding/json"
  "net/http"
)

type Preset struct {
  ID string `json:"id"`
  Name string `json:"name"`
  SampleRateHz int `json:"sampleRateHz"`
  FramesPerBlock int `json:"framesPerBlock"`
  Gain float64 `json:"gain"`
}

// Preset / config distribution: single responsibility — serve versioned presets.
func Handler(w http.ResponseWriter, r *http.Request) {
  presets := []Preset{{ID: "default", Name: "Default", SampleRateHz: 48000, FramesPerBlock: 128, Gain: 0.8}}
  w.Header().Set("Content-Type", "application/json")
  json.NewEncoder(w).Encode(presets)
}
