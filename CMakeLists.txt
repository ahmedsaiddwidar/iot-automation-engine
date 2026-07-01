cmake_minimum_required(VERSION 3.20)
project(iot_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)          # std::jthread / std::stop_token live here
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# --- pybind11: compiles the C++ core into an importable Python module ---------
find_package(pybind11 CONFIG QUIET)
if(NOT pybind11_FOUND)
  FetchContent_Declare(pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11.git
    GIT_TAG        v2.13.6)
  FetchContent_MakeAvailable(pybind11)
endif()

# --- nlohmann/json: header-only JSON parsing for the device config ------------
find_package(nlohmann_json CONFIG QUIET)
if(NOT nlohmann_json_FOUND)
  FetchContent_Declare(nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3)
  FetchContent_MakeAvailable(nlohmann_json)
endif()

# Produces iot_engine.<so|pyd> importable from Python as `import iot_engine`.
pybind11_add_module(iot_engine
  src/Device.cpp
  src/DeviceFactory.cpp
  src/Command.cpp
  src/Observer.cpp
  src/Engine.cpp
  src/bindings.cpp)

target_include_directories(iot_engine PRIVATE include)
target_link_libraries(iot_engine PRIVATE nlohmann_json::nlohmann_json)
