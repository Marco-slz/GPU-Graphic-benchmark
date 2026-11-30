-- Defines the SQLite schema for device identity and GPU-specific properties. The devices table stores names and descriptive metadata; gpu_properties stores hardware measurements and unified-memory capability, linked to a device identifier.

-- Device identity and user-provided metadata.
CREATE TABLE IF NOT EXISTS devices(
    id INTEGER PRIMARY KEY,
    device_type TEXT NOT NULL CHECK(device_type in ('GPU')),
    device_name TEXT NOT NULL UNIQUE,
    device_description TEXT DEFAULT '',
    model INTEGER,
    vendor INTEGER

);

-- Hardware measurements and capability flags, keyed to the device record.
CREATE TABLE IF NOT EXISTS gpu_properties(
    id INTEGER PRIMARY KEY,
    device_id INTEGER UNIQUE,
    clock_speed NUMERIC,
    vram_capacity NUMERIC,
    unified INTEGER NOT NULL DEFAULT 0,

    FOREIGN KEY(device_id) REFERENCES devices(id)
);

-- Persisted sphere stress-test summaries recorded when toggling a test off.
CREATE TABLE IF NOT EXISTS sphere_test_results(
    id INTEGER PRIMARY KEY,
    gpu_name TEXT DEFAULT '',
    detail_level INTEGER NOT NULL,
    stress_level INTEGER NOT NULL,
    duration_ms INTEGER NOT NULL,
    min_fps REAL NOT NULL,
    max_fps REAL NOT NULL,
    avg_fps REAL NOT NULL,
    min_clock_ghz REAL NOT NULL,
    max_clock_ghz REAL NOT NULL,
    avg_clock_ghz REAL NOT NULL,
    created_at TEXT DEFAULT CURRENT_TIMESTAMP
);
