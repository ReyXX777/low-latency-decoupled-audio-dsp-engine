package telemetry

import (
  "bytes"
  "net/http/httptest"
  "testing"
)

func TestTelemetryAcceptsSanitizedEvent(t *testing.T) {
  req := httptest.NewRequest("POST", "/telemetry", bytes.NewBufferString(`{"kind":"TIMING_AND_PEAKS","peak":0.5}`))
  rec := httptest.NewRecorder()
  Handler(rec, req)
  if rec.Code != 200 { t.Fatalf("expected 200, got %d", rec.Code) }
}
