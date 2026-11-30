# Build and run instructions

## Requirements

- CMake 3.16 or newer.
- A C++23-capable compiler.
- Qt 6 with the Widgets and Sql modules.
- OpenCL development headers and a compatible runtime/platform.

The project uses Qt's `QSQLITE` driver. GPU discovery requires an OpenCL platform supported by the machine's installed runtime. The benchmark UI is not connected to benchmark execution; the Test button currently performs no test.

## Build on macOS

Run the commands from the repository root:

```sh
cmake -S . -B build
cmake --build build
```

If configuration reports `Could NOT find OpenCL (missing: OpenCL_LIBRARY)` on macOS, point CMake at Apple's system framework:

```sh
cmake -S . -B build -DOpenCL_LIBRARY=/System/Library/Frameworks/OpenCL.framework
cmake --build build
```

Launch the application from the repository root so its relative SQLite database path resolves correctly:

```sh
./build/test.app/Contents/MacOS/test
```

You can also open the app bundle with:

```sh
open build/test.app
```

## Runtime behavior and limitations

- The **Scan** button queries OpenCL and displays a dialog if scanning throws an exception or finds no GPUs. Initial GPU discovery happens while `Backend` is being created, before the main window is shown; an initialization failure may therefore prevent the GUI from opening.
- GPU properties are reported by the OpenCL implementation. Some devices or runtimes may not expose every property.
- The GUI supports saving named GPU records, viewing stored records, and deleting them. The SQLite file is `assets/database/database.db`, relative to the process working directory.
- Benchmark classes and result panels are unfinished scaffolding. No GPU benchmark is run and no performance results are produced.
