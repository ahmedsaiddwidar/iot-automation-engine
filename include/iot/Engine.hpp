#pragma once
// -----------------------------------------------------------------------------
// Engine.hpp  —  Owns the device registry, the command queue, and the observers.
//   Runs a fixed-timestep loop on its own std::jthread (cooperative stop,
//   auto-join). This is the ONLY thread that mutates device state.
//   Not copyable/movable (holds a mutex) -> always lives behind a pointer.
// -----------------------------------------------------------------------------
#include <chrono>
#include <memory>
#include <thread>
#include <vector>
#include "iot/Device.hpp"
#include "iot/Command.hpp"
#include "iot/Observer.hpp"
#include "iot/ThreadSafeQueue.hpp"

class Engine {
public:
    // Build an engine from a JSON config file. Returned via unique_ptr because
    // Engine is non-movable (its queue owns a std::mutex).
    static std::unique_ptr<Engine> from_json(const std::string& config_path);

    ~Engine();

    void start();  // spawns the worker jthread
    void stop();   // requests stop and joins

    // Called from the Python side. Both are non-blocking: they just enqueue.
    void set_value(const std::string& id, double value);
    void toggle(const std::string& id);

    void add_observer(std::shared_ptr<IObserver> obs);

private:
    Engine() = default;                 // use from_json()
    void run(std::stop_token st);       // the fixed-timestep loop
    void notify(const DeviceEvent& e);

    DeviceRegistry devices_;
    ThreadSafeQueue<std::unique_ptr<ICommand>> queue_;
    std::vector<std::shared_ptr<IObserver>> observers_;

    std::chrono::milliseconds tick_period_{50};  // 20 Hz default
    double tick_dt_{0.05};                        // seconds per tick
    std::jthread worker_;                         // auto-joining, stop-aware
};
