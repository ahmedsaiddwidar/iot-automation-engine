// Engine.cpp — the real-time core: config loading + the fixed-timestep loop.
#include "iot/Engine.hpp"
#include "iot/DeviceFactory.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

std::unique_ptr<Engine> Engine::from_json(const std::string& config_path) {
    std::ifstream f(config_path);
    if (!f) throw std::runtime_error("cannot open config: " + config_path);

    nlohmann::json j;
    f >> j;

    // Private ctor: use `new` because make_unique can't reach it.
    std::unique_ptr<Engine> engine(new Engine());

    const int hz = j.value("tick_hz", 20);
    engine->tick_period_ = std::chrono::milliseconds(1000 / std::max(1, hz));
    engine->tick_dt_     = 1.0 / std::max(1, hz);

    auto& factory = DeviceFactory::instance();
    for (const auto& d : j.at("devices")) {
        auto dev = factory.create(
            d.at("type").get<std::string>(),
            d.at("id").get<std::string>(),
            d.value("params", nlohmann::json::object()));
        engine->devices_.emplace(dev->id(), std::move(dev));
    }
    return engine;
}

Engine::~Engine() { stop(); }

void Engine::start() {
    // jthread injects a stop_token into the lambda's parameter automatically.
    worker_ = std::jthread([this](std::stop_token st) { run(st); });
}

void Engine::stop() {
    if (worker_.joinable()) {
        worker_.request_stop();
        worker_.join();
    }
}

void Engine::set_value(const std::string& id, double value) {
    queue_.push(std::make_unique<SetValueCommand>(id, value));
}

void Engine::toggle(const std::string& id) {
    queue_.push(std::make_unique<ToggleCommand>(id));
}

void Engine::add_observer(std::shared_ptr<IObserver> obs) {
    observers_.push_back(std::move(obs));
}

void Engine::notify(const DeviceEvent& e) {
    // Called with NO lock held, so a Python observer may safely take the GIL.
    for (auto& obs : observers_) obs->on_event(e);
}

void Engine::run(std::stop_token st) {
    using clock = std::chrono::steady_clock;
    while (!st.stop_requested()) {
        const auto tick_start = clock::now();

        // 1. Drain all pending commands (non-blocking).
        std::unique_ptr<ICommand> cmd;
        while (queue_.try_pop(cmd)) cmd->execute(devices_);

        // 2. Advance every device; emit events for those that changed.
        for (auto& [id, dev] : devices_) {
            if (auto ev = dev->update(tick_dt_)) notify(*ev);
        }

        // 3. Hold the fixed tick rate (sleep_until avoids drift accumulation).
        std::this_thread::sleep_until(tick_start + tick_period_);
    }
}
