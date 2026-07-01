// Command.cpp — command execution. Runs on the engine thread while draining.
#include "iot/Command.hpp"

SetValueCommand::SetValueCommand(std::string id, double value)
    : id_(std::move(id)), value_(value) {}

void SetValueCommand::execute(DeviceRegistry& devices) {
    if (auto it = devices.find(id_); it != devices.end())
        it->second->set_target(value_);
    // Unknown ids are silently ignored — a command must never crash the loop.
}

ToggleCommand::ToggleCommand(std::string id) : id_(std::move(id)) {}

void ToggleCommand::execute(DeviceRegistry& devices) {
    if (auto it = devices.find(id_); it != devices.end())
        it->second->toggle();
}
