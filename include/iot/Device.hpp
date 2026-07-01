#pragma once
// -----------------------------------------------------------------------------
// Device.hpp  —  Abstract device + concrete device types + the registry alias.
//   Pattern: base class hierarchy; concretes are built by DeviceFactory.
//   Rule: ONLY the engine thread ever calls update()/set_target()/toggle(),
//         so devices need no internal locking (single-writer invariant).
// -----------------------------------------------------------------------------
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include "iot/Observer.hpp"   // DeviceEvent

class Device {
public:
    Device(std::string id, std::string type)
        : id_(std::move(id)), type_(std::move(type)) {}
    virtual ~Device() = default;

    const std::string& id()   const { return id_; }
    const std::string& type() const { return type_; }

    // Advance one timestep. Returns an event ONLY when the reported value changed
    // (so observers/logs are not flooded every single tick).
    virtual std::optional<DeviceEvent> update(double dt) = 0;

    // Command hooks. Default no-op: a device implements only what it supports.
    virtual void set_target(double /*value*/) {}
    virtual void toggle() {}

protected:
    std::string id_;
    std::string type_;
};

using DeviceRegistry = std::unordered_map<std::string, std::unique_ptr<Device>>;

// ---- Concrete devices (implemented in Device.cpp) --------------------------

// Reports a temperature that drifts toward `ambient_`. Emits its first reading
// once, then stays quiet until the value moves (e.g. ambient changed).
class TemperatureSensor : public Device {
public:
    TemperatureSensor(std::string id, double ambient, double noise)
        : Device(std::move(id), "temperature_sensor"),
          ambient_(ambient), current_(ambient), noise_(noise) {}
    std::optional<DeviceEvent> update(double dt) override;
    void set_target(double v) override { ambient_ = v; } // external heat source
private:
    double ambient_, current_, noise_, last_reported_{-1e9};
};

// Drives `current_` toward `target_` each tick. set_target() changes the target.
class Thermostat : public Device {
public:
    Thermostat(std::string id, double target, double power)
        : Device(std::move(id), "thermostat"),
          target_(target), current_(target), power_(power) {}
    std::optional<DeviceEvent> update(double dt) override;
    void set_target(double v) override { target_ = v; }
private:
    double target_, current_, power_, last_reported_{-1e9};
};

// Simple on/off device. toggle() flips it; set_target(v) sets on = (v != 0).
class Light : public Device {
public:
    Light(std::string id, bool on) : Device(std::move(id), "light"), on_(on) {}
    std::optional<DeviceEvent> update(double dt) override;
    void toggle() override { on_ = !on_; dirty_ = true; }
    void set_target(double v) override {
        bool n = (v != 0.0);
        if (n != on_) { on_ = n; dirty_ = true; }
    }
private:
    bool on_;
    bool dirty_{true};  // emit initial state once
};
