# Architecture

## Flow of one command

1. A Python script calls `engine.set_value("thermostat", 24.0)`.
2. That constructs a `SetValueCommand` and `push()`es it onto the
   `ThreadSafeQueue`. The call returns immediately — **non-blocking**.
3. On its next tick, the engine thread drains the queue and runs
   `command.execute(devices)`, which calls `thermostat.set_target(24.0)`.
4. Each subsequent tick, `Thermostat::update()` moves its value toward the
   target and returns a `DeviceEvent` when the value changed.
5. The engine calls `notify()` -> every observer's `on_event()` fires. A Python
   observer callback receives `(device_id, type, value)`.

## Components

| File | Role | Pattern |
|------|------|---------|
| `Device.hpp/.cpp` | device base + concrete devices (sensor, thermostat, light) | hierarchy |
| `DeviceFactory.*` | type-string -> creator registry; builds devices from JSON | Factory |
| `Command.hpp/.cpp` | deferred mutations placed on the queue | Command |
| `ThreadSafeQueue.hpp` | the one shared structure across threads | — |
| `Observer.hpp` + `Engine::notify` | push state changes out | Observer |
| `Engine.hpp/.cpp` | owns registry + queue + observers; runs the loop | — |
| `bindings.cpp` | pybind11 bridge; Python is the host | — |

## The loop (Engine::run)

Every tick, in order: (1) drain all pending commands, (2) update every device
and emit change-events, (3) `sleep_until` the next tick boundary to hold a
fixed rate without drift.
