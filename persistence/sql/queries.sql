-- Named queries used by C++ repository + Go cloud service.
-- name: get_preset_by_id
SELECT * FROM presets WHERE id = ?;
-- name: list_presets_for_user
SELECT * FROM presets WHERE user_id = ? ORDER BY updated_at DESC;
-- name: upsert_device_config
INSERT INTO device_configs(device_id, preset_id, config_json, schema_version) VALUES (?,?,?,?)
ON CONFLICT(device_id) DO UPDATE SET preset_id=excluded.preset_id, config_json=excluded.config_json, schema_version=excluded.schema_version;
-- name: insert_telemetry_summary
INSERT INTO telemetry_summary(device_id, kind, peak, xrun_count) VALUES (?,?,?,?);
-- name: insert_audit
INSERT INTO audit_log(user_id, action, detail) VALUES (?,?,?);
