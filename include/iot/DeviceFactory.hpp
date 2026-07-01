#pragma once
// -----------------------------------------------------------------------------
// DeviceFactory.hpp  —  Factory pattern with a type-string -> creator registry.
//   Data-driven: adding a device type = registering one lambda. No switch to
//   edit, no engine code to touch. See docs/EXTENDING.md.
// -----------------------------------------------------------------------------
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>
#include "iot/Device.hpp"

class DeviceFactory {
public:
    using Creator = std::function<
        std::unique_ptr<Device>(const std::string& id, const nlohmann::json& params)>;

    static DeviceFactory& instance();  // singleton, built-ins registered on init

    void register_type(const std::string& type, Creator creator);
    std::unique_ptr<Device> create(const std::string& type,
                                   const std::string& id,
                                   const nlohmann::json& params) const;
private:
    std::unordered_map<std::string, Creator> creators_;
};
