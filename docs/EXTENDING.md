# Extending: add a new device type

Adding a device is a **one-lambda** change to the factory — no engine code, no
`switch`, no queue changes.

## 1. Write the device (in `Device.hpp` + `Device.cpp`)

```cpp
// Device.hpp
class Humidifier : public Device {
public:
    Humidifier(std::string id, double level)
        : Device(std::move(id), "humidifier"), level_(level) {}
    std::optional<DeviceEvent> update(double dt) override;
    void set_target(double v) override { target_ = v; }
private:
    double level_, target_{level_}, last_reported_{-1e9};
};
```

```cpp
// Device.cpp
std::optional<DeviceEvent> Humidifier::update(double dt) {
    level_ += (target_ - level_) * std::min(1.0, 0.3 * dt);
    if (std::abs(level_ - last_reported_) > 0.05) {
        last_reported_ = level_;
        return DeviceEvent{id_, type_, level_};
    }
    return std::nullopt;
}
```

## 2. Register it (in `DeviceFactory.cpp`, inside `instance()`)

```cpp
f.register_type("humidifier",
    [](const std::string& id, const nlohmann::json& p) {
        return std::make_unique<Humidifier>(id, p.value("level", 40.0));
    });
```

## 3. Use it (in `config/devices.json`)

```json
{ "id": "bedroom_hum", "type": "humidifier", "params": { "level": 45.0 } }
```

That's it. Rebuild and the device is live — Python can `set_value("bedroom_hum",
55.0)` with no binding changes, because control goes through the generic
`set_value`/`toggle` command path.
