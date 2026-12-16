package main

import (
  "encoding/json"
  "log"
  "net/http"
  "rae/cloud/internal/auth"
  "rae/cloud/internal/fleet"
  "rae/cloud/internal/preset"
  "rae/cloud/internal/telemetry"
)

func main() {
  mux := http.NewServeMux()
  mux.HandleFunc("/health", func(w http.ResponseWriter, r *http.Request) { json.NewEncoder(w).Encode(map[string]string{"status": "ok"}) })
  mux.Handle("/presets", auth.Middleware(http.HandlerFunc(preset.Handler)))
  mux.Handle("/telemetry", auth.Middleware(http.HandlerFunc(telemetry.Handler)))
  mux.Handle("/fleet", auth.Middleware(http.HandlerFunc(fleet.Handler)))
  log.Println("rae cloud listening :8080")
  log.Fatal(http.ListenAndServe(":8080", mux))
}
