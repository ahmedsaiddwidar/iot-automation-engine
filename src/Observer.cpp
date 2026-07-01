// Observer.cpp — the default stdout observer.
#include "iot/Observer.hpp"
#include <cstdio>

void LoggingObserver::on_event(const DeviceEvent& e) {
    std::printf("[event] %-14s (%s) -> %.2f\n",
                e.device_id.c_str(), e.type.c_str(), e.value);
    std::fflush(stdout);
}
