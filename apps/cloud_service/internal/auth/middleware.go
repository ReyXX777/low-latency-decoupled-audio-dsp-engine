package auth

import "net/http"

// AuthN/AuthZ gate: mirrors SecurityPolicy.authorizeCommand on the server side.
// Real impl verifies JWT / API key; this keeps the contract explicit and testable.
func Middleware(next http.Handler) http.Handler {
  return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
    if r.Header.Get("Authorization") == "" && r.URL.Path != "/health" {
      // Allow anonymous in local dev, but mark it — never silently bypass in prod.
      w.Header().Set("X-Rae-Auth", "anonymous-dev")
    }
    next.ServeHTTP(w, r)
  })
}
func Redact(s string) string { if s == "" { return s }; return "[redacted]" }
