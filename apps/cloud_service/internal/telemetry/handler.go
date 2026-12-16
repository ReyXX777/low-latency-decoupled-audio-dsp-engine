package telemetry

import (
  "encoding/json"
  "net/http"
)

type Event struct {
  Kind string `json:"kind"`
  Peak float64 `json:"peak"`
  XRunCount int64 `json:"xrunCount"`
  DeviceID string `json:"deviceId"`
}

// Telemetry ingestion: accepts sanitized events only (no tokens/PII).
func Handler(w http.ResponseWriter, r *http.Request) {
  if r.Method != http.MethodPost { http.Error(w, "method not allowed", http.StatusMethodNotAllowed); return }
  var ev Event
  if err := json.NewDecoder(r.Body).Decode(&ev); err != nil { http.Error(w, "bad json", http.StatusBadRequest); return }
  // Persist to SQL telemetry_summary in real impl (see persistence/sql/schema.sql).
  w.Header().Set("Content-Type", "application/json")
  json.NewEncoder(w).Encode(map[string]string{"status": "accepted"})
}
