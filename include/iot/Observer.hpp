#pragma once
// -----------------------------------------------------------------------------
// Observer.hpp  —  Observer pattern for state-change notifications.
//   Owns: the DeviceEvent value type + the IObserver interface.
//   Gotcha: on_event() is invoked on the ENGINE THREAD. A Python observer must
//           acquire the GIL before touching Python objects (see bindings.cpp).
// -----------------------------------------------------------------------------
#include <string>

// Emitted whenever a device's reported value changes during a tick.
struct DeviceEvent {
    std::string device_id;
    std::string type;
    double      value;
};

// Anything that wants to be told about device state changes implements this.
struct IObserver {
    virtual ~IObserver() = default;
    virtual void on_event(const DeviceEvent& e) = 0;
};

// Default observer: prints events to stdout. Pure C++ — never touches Python.
class LoggingObserver : public IObserver {
public:
    void on_event(const DeviceEvent& e) override;
};
