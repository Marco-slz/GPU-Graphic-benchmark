# GPU Graphics Benchmark

A Qt Widgets desktop application that discovers GPUs through OpenCL, displays their reported hardware properties, and lets users save and manage GPU records in a SQLite database.

## Features

- Scan OpenCL platforms for GPU devices and select a discovered GPU.
- Display the selected GPU's vendor, model, VRAM capacity, base clock, and unified-memory status.
- Save a selected GPU with a user-provided name and optional description. Names are limited to 50 characters; descriptions are limited to 500 characters.
- Browse saved GPU records and delete a selected record.
- Persist device and GPU-property records in SQLite, using a transaction to keep related database rows consistent.
- Show dialogs for scan, save, validation, and deletion errors handled by the GUI.

## Benchmark status

The benchmark classes, parameter controls, and results panel are scaffolding only. The **Test** button does not run a benchmark, and the application does not currently measure or report GPU performance. The app currently focuses on GPU discovery and saved-device management.

## Build and run

See [BUILD_AND_RUN.md](BUILD_AND_RUN.md) for dependencies and macOS build and launch instructions.

## Requirements

- CMake 3.16 or newer.
- A C++23-capable compiler.
- Qt 6 with the Widgets and Sql modules.
- OpenCL development headers and a compatible OpenCL runtime/platform for GPU discovery.

The project uses Qt's `QSQLITE` driver for persistence. The database file is located at `assets/database/database.db`, using a path relative to the working directory. Launch the executable from the repository root so the database path resolves as expected.

## Project layout

```text
src/
├── backend/
│   ├── database_management/
│   ├── devices/
│   ├── gpu_benchmark/     # Benchmark scaffolding; not connected to execution
│   ├── gpu_scanner/
│   └── test/              # Test orchestration scaffolding
└── gui/
    ├── components/
    ├── main_window/
    ├── sections/
    │   ├── gpu_section/
    │   └── stored_gpu_section/
    └── sidebar/
assets/
├── database/
├── icons/
└── images/
```
