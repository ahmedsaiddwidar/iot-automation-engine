"""End-to-end smoke test: the engine boots from JSON, runs, and emits events."""
import os
import time

import iot_engine

CONFIG = os.path.join(os.path.dirname(__file__), "..", "config", "devices.json")


def test_engine_emits_events_and_stops_cleanly():
    events = []
    engine = iot_engine.Engine.from_json(CONFIG)
    engine.subscribe(lambda i, t, v: events.append((i, t, v)))
    engine.start()
    try:
        time.sleep(0.3)
        engine.set_value("thermostat", 25.0)   # should produce a stream of events
        time.sleep(1.0)
    finally:
        engine.stop()

    ids = {e[0] for e in events}
    assert "thermostat" in ids, "thermostat never reported"
    # Its value should have moved up from the 21.0 start toward 25.0.
    therm_values = [v for (i, _, v) in events if i == "thermostat"]
    assert therm_values[-1] > therm_values[0]


def test_unknown_device_id_is_ignored():
    engine = iot_engine.Engine.from_json(CONFIG)
    engine.start()
    try:
        engine.set_value("does_not_exist", 1.0)  # must not crash the loop
        time.sleep(0.2)
    finally:
        engine.stop()
