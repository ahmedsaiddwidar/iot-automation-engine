// bindings.cpp — the C++/Python bridge (pybind11). Python is the host.
#include <pybind11/pybind11.h>
#include <pybind11/functional.h>   // allow passing a Python callable as observer
#include "iot/Engine.hpp"

namespace py = pybind11;

// Adapter so a plain Python function can act as an IObserver.
// on_event() runs on the ENGINE THREAD, so we must hold the GIL before we
// touch any Python object.
class PyObserver : public IObserver {
public:
    explicit PyObserver(py::function cb) : cb_(std::move(cb)) {}
    void on_event(const DeviceEvent& e) override {
        py::gil_scoped_acquire gil;                 // <-- required
        cb_(e.device_id, e.type, e.value);
    }
private:
    py::function cb_;
};

PYBIND11_MODULE(iot_engine, m) {
    m.doc() = "Hybrid C++/Python IoT simulator core";

    py::class_<Engine>(m, "Engine")
        .def_static("from_json", &Engine::from_json, py::arg("config_path"),
                    "Build an engine from a JSON config file.")
        // Release the GIL around start() so Python threads keep running freely.
        .def("start", &Engine::start, py::call_guard<py::gil_scoped_release>())
        .def("stop",  &Engine::stop,  py::call_guard<py::gil_scoped_release>())
        .def("set_value", &Engine::set_value, py::arg("id"), py::arg("value"),
             "Non-blocking: enqueue a set-target command.")
        .def("toggle", &Engine::toggle, py::arg("id"),
             "Non-blocking: enqueue a toggle command.")
        .def("subscribe",
             [](Engine& e, py::function cb) {
                 e.add_observer(std::make_shared<PyObserver>(std::move(cb)));
             },
             py::arg("callback"),
             "Register a callback(device_id, type, value) for state changes.");
}
