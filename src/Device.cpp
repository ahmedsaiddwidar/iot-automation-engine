// Device.cpp — concrete device physics. All of this runs on the engine thread.
#include "iot/Device.hpp"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kEmitEpsilon = 0.05;  // report only meaningful changes
}

std::optional<DeviceEvent> TemperatureSensor::update(double dt) {
    // First-order drift toward ambient (time-constant style approach).
    current_ += (ambient_ - current_) * std::min(1.0, 0.5 * dt);
    if (std::abs(current_ - last_reported_) > kEmitEpsilon) {
        last_reported_ = current_;
        return DeviceEvent{id_, type_, current_};
    }
    return std::nullopt;
}

std::optional<DeviceEvent> Thermostat::update(double dt) {
    // Move current toward target; `power_` is how aggressively it corrects.
    current_ += (target_ - current_) * std::min(1.0, power_ * dt);
    if (std::abs(current_ - last_reported_) > kEmitEpsilon) {
        last_reported_ = current_;
        return DeviceEvent{id_, type_, current_};
    }
    return std::nullopt;
}

std::optional<DeviceEvent> Light::update(double /*dt*/) {
    if (dirty_) {                       // only emit when state actually changed
        dirty_ = false;
        return DeviceEvent{id_, type_, on_ ? 1.0 : 0.0};
    }
    return std::nullopt;
}
