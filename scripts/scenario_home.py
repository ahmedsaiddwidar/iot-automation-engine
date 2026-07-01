#!/usr/bin/env python3
"""A slightly richer scenario: drive the thermostat through a small schedule
and blink the light, showing that Python scripting stays fully in control."""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "build"))
import iot_engine  # noqa: E402

CONFIG = os.path.join(os.path.dirname(__file__), "..", "config", "devices.json")


def main():
    engine = iot_engine.Engine.from_json(CONFIG)
    engine.subscribe(lambda i, t, v: print(f"[home] {i:<14} {t} = {v:.2f}"))
    engine.start()
    try:
        for target in (23.0, 20.0, 22.0):
            print(f">> schedule: thermostat -> {target}")
            engine.set_value("thermostat", target)
            time.sleep(1.5)
        for _ in range(3):
            engine.toggle("porch_light")
            time.sleep(0.4)
    finally:
        engine.stop()


if __name__ == "__main__":
    main()
