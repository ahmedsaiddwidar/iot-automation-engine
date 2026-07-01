# Concurrency model

## Single-writer invariant

**Only the engine thread mutates device state.** Python threads never touch a
`Device` directly — they only `push()` commands. Because of this rule:

- Devices need **no internal mutex**.
- The **only** shared mutable structure is the command queue.

If you ever feel the urge to add a lock to a device, the single-writer rule was
violated somewhere — fix that instead.

## The queue is the boundary

`ThreadSafeQueue` guards a `std::queue` with one `std::mutex`. `push()` (any
thread) and `try_pop()` (engine thread) each take the lock only for the O(1)
enqueue/dequeue, so pushing a command never blocks the simulation.

## Fixed timestep

The loop uses `std::this_thread::sleep_until(tick_start + period)` rather than
`sleep_for(period)`, so per-tick work does not accumulate into clock drift.

## The GIL

- The engine loop is **pure C++** and holds the GIL nowhere, so it runs freely
  even while Python is busy.
- The **one** place Python is touched from the engine thread is a Python
  observer callback. `PyObserver::on_event` therefore does
  `py::gil_scoped_acquire` before calling back into Python.
- `notify()` runs with **no C++ lock held**, so acquiring the GIL there cannot
  deadlock against a Python thread that is inside `push()`.
- `start()`/`stop()` are wrapped with `gil_scoped_release` so the Python host
  keeps running while the engine thread lives.
