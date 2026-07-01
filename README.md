# IoT Automation Engine

A hybrid IoT simulator: a **C++20 real-time core** compiled as a Python
extension module, driven by **flexible Python scripts**. The C++ engine runs a
fixed-timestep loop on its own thread; Python pushes commands onto a thread-safe
queue without ever blocking the simulation.

- **Core (C++20):** device simulation + a fixed-rate loop on `std::jthread`.
- **Control (Python):** `import iot_engine`, build from JSON, subscribe, command.
- **Patterns:** Command (queue), Factory (JSON -> devices), Observer (events).
- **Ship:** multi-stage Docker image.

```
Python host  --enqueue-->  ThreadSafeQueue  --drain-->  Engine loop (jthread)
     ^                                                        |
     |------------------ Observer events ---------------------|
```

## Build

Requires a C++20 compiler (GCC 10+/Clang 14+), CMake 3.20+, and Python 3.8+
with dev headers. pybind11 and nlohmann/json are fetched automatically.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run

```bash
python scripts/run_simulation.py      # scripts add ./build to sys.path
python scripts/scenario_home.py       # a richer scenario
```

Expected: initial device states print once, then the thermostat streams values
as it climbs toward its new target, with a light-toggle event interleaved —
proof the C++ loop runs concurrently with Python control.

## Test

```bash
pip install pytest
PYTHONPATH=build pytest tests/ -v
```

## Docker

```bash
docker build -t iot-engine .
docker run --rm iot-engine
```

## Layout

```
include/iot/   headers (Device, DeviceFactory, Command, ThreadSafeQueue,
               Observer, Engine)
src/           implementations + bindings.cpp (pybind11 bridge)
config/        devices.json (data-driven device list)
scripts/       Python host scripts
tests/         pytest smoke tests
docs/          ARCHITECTURE / CONCURRENCY / EXTENDING
```

See `docs/` for the design walkthrough. Adding a device type is a one-lambda
change — see `docs/EXTENDING.md`.
