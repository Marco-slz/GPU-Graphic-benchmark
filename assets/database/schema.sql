CREATE TABLE IF NOT EXISTS devices(
    id INTEGER PRIMARY KEY,
    device_type TEXT NOT NULL CHECK(device_type in ('GPU')),
    device_name TEXT NOT NULL UNIQUE,
    device_description TEXT DEFAULT '',
    model INTEGER,
    vendor INTEGER

);

CREATE TABLE IF NOT EXISTS gpu_properties(
    id INTEGER PRIMARY KEY,
    device_id INTEGER UNIQUE,
    clock_speed NUMERIC,
    vram_capacity NUMERIC,
    unified INTEGER NOT NULL DEFAULT 0,

    FOREIGN KEY(device_id) REFERENCES devices(id)
);
