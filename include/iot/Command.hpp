#pragma once
// -----------------------------------------------------------------------------
// Command.hpp  —  Command pattern. A command is a deferred mutation that the
//   engine thread runs when it drains the queue. Decouples "what Python asked
//   for" from "when it happens", which is what makes control non-blocking.
// -----------------------------------------------------------------------------
#include <string>
#include "iot/Device.hpp"

struct ICommand {
    virtual ~ICommand() = default;
    virtual void execute(DeviceRegistry& devices) = 0;
};

class SetValueCommand : public ICommand {
public:
    SetValueCommand(std::string id, double value);
    void execute(DeviceRegistry& devices) override;
private:
    std::string id_;
    double value_;
};

class ToggleCommand : public ICommand {
public:
    explicit ToggleCommand(std::string id);
    void execute(DeviceRegistry& devices) override;
private:
    std::string id_;
};
