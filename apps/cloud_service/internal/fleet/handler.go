package fleet

import (
  "encoding/json"
  "net/http"
)

// Fleet / auth endpoints: list device health summaries.
func Handler(w http.ResponseWriter, r *http.Request) {
  json.NewEncoder(w).Encode([]map[string]string{{"deviceId": "dev-001", "state": "STREAMING"}})
}
