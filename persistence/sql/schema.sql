-- Relational storage: presets, device configs, audit/telemetry summaries, schema-versioned records.
CREATE TABLE IF NOT EXISTS schema_version (version INTEGER PRIMARY KEY, applied_at TEXT NOT NULL DEFAULT (datetime('now')));
CREATE TABLE IF NOT EXISTS users (id TEXT PRIMARY KEY, display_name TEXT NOT NULL, created_at TEXT NOT NULL DEFAULT (datetime('now')));
CREATE TABLE IF NOT EXISTS devices (id TEXT PRIMARY KEY, user_id TEXT REFERENCES users(id), name TEXT NOT NULL, last_seen TEXT);
CREATE TABLE IF NOT EXISTS presets (
  id TEXT PRIMARY KEY, user_id TEXT REFERENCES users(id), name TEXT NOT NULL,
  sample_rate_hz INTEGER NOT NULL CHECK (sample_rate_hz IN (44100,48000,96000)),
  channels INTEGER NOT NULL CHECK (channels BETWEEN 1 AND 8),
  frames_per_block INTEGER NOT NULL CHECK (frames_per_block BETWEEN 32 AND 1024),
  gain REAL NOT NULL, cutoff_hz REAL NOT NULL, schema_version INTEGER NOT NULL DEFAULT 1,
  created_at TEXT NOT NULL DEFAULT (datetime('now')), updated_at TEXT NOT NULL DEFAULT (datetime('now'))
);
CREATE TABLE IF NOT EXISTS device_configs (
  device_id TEXT PRIMARY KEY REFERENCES devices(id),
  preset_id TEXT REFERENCES presets(id),
  config_json TEXT NOT NULL, schema_version INTEGER NOT NULL DEFAULT 1
);
CREATE TABLE IF NOT EXISTS telemetry_summary (
  id INTEGER PRIMARY KEY AUTOINCREMENT, device_id TEXT REFERENCES devices(id),
  kind TEXT NOT NULL, peak REAL NOT NULL, xrun_count INTEGER NOT NULL DEFAULT 0,
  recorded_at TEXT NOT NULL DEFAULT (datetime('now'))
);
CREATE TABLE IF NOT EXISTS audit_log (
  id INTEGER PRIMARY KEY AUTOINCREMENT, user_id TEXT, action TEXT NOT NULL,
  detail TEXT NOT NULL, created_at TEXT NOT NULL DEFAULT (datetime('now'))
);
INSERT INTO schema_version(version) VALUES (1);
