// DeviceFactory.cpp — singleton + built-in device registrations.
#include "iot/DeviceFactory.hpp"
#include <stdexcept>

DeviceFactory& DeviceFactory::instance() {
    static DeviceFactory factory;
    // Register the built-in types exactly once, on first access.
    static const bool initialized = [] {
        auto& f = factory;
        f.register_type("temperature_sensor",
            [](const std::string& id, const nlohmann::json& p) {
                return std::make_unique<TemperatureSensor>(
                    id, p.value("ambient", 20.0), p.value("noise", 0.0));
            });
        f.register_type("thermostat",
            [](const std::string& id, const nlohmann::json& p) {
                return std::make_unique<Thermostat>(
                    id, p.value("target", 21.0), p.value("power", 0.5));
            });
        f.register_type("light",
            [](const std::string& id, const nlohmann::json& p) {
                return std::make_unique<Light>(id, p.value("on", false));
            });
        return true;
    }();
    (void)initialized;
    return factory;
}

void DeviceFactory::register_type(const std::string& type, Creator creator) {
    creators_[type] = std::move(creator);
}

std::unique_ptr<Device> DeviceFactory::create(
        const std::string& type, const std::string& id,
        const nlohmann::json& params) const {
    auto it = creators_.find(type);
    if (it == creators_.end())
        throw std::runtime_error("unknown device type: " + type);
    return it->second(id, params);
}
