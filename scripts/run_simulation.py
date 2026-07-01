#!/usr/bin/env python3
"""Host script: build the engine from JSON, subscribe to events, then push
non-blocking commands while the C++ core runs on its own thread."""
import os
import sys
import time

# Let the script find the compiled module in ./build without setting PYTHONPATH.
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "build"))
import iot_engine  # noqa: E402

CONFIG = os.path.join(os.path.dirname(__file__), "..", "config", "devices.json")


def on_event(device_id, type_, value):
    print(f"[py ] {device_id:<14} ({type_}) -> {value:.2f}")


def main():
    engine = iot_engine.Engine.from_json(CONFIG)
    engine.subscribe(on_event)
    engine.start()                       # spawns the C++ thread; returns at once
    try:
        time.sleep(1.0)
        print(">> set thermostat target to 24.0")
        engine.set_value("thermostat", 24.0)   # non-blocking
        time.sleep(2.0)
        print(">> toggle porch_light")
        engine.toggle("porch_light")
        time.sleep(0.5)
    finally:
        engine.stop()
        print(">> engine stopped cleanly")


if __name__ == "__main__":
    main()
