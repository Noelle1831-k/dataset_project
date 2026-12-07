#include "app.hpp"

namespace sg {
namespace store {

State new_state() {
    State state;
    state.devices.reserve(MAX_DEVICES);
    return state;
}

int status_for(int risk, int trust) {
    if (risk >= 700 || trust <= 150) {
        return 1;
    }
    return 0;
}

void refresh_status(Device& device) {
    device.status = status_for(device.risk, device.trust);
}

Device make_device(const std::string& id, int trust) {
    Device device;
    device.id = id;
    device.trust = trust;
    device.risk = 0;
    device.status = status_for(0, trust);
    device.scans = 0;
    device.last_sev = 0;
    return device;
}

Device* find_device(State& state, const std::string& id) {
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        if (state.devices[i].id == id) {
            return &state.devices[i];
        }
    }
    return nullptr;
}

const Device* find_device(const State& state, const std::string& id) {
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        if (state.devices[i].id == id) {
            return &state.devices[i];
        }
    }
    return nullptr;
}

int device_count(const State& state) {
    return static_cast<int>(state.devices.size());
}

State snapshot(const State& state) {
    State saved;
    saved.devices = state.devices;
    return saved;
}

void restore(State& state, const State& saved) {
    state.devices = saved.devices;
}

std::string format_device(const Device& device) {
    std::string line = "DEV " + device.id;
    line += " " + std::to_string(device.trust);
    line += " " + std::to_string(device.risk);
    line += " " + std::to_string(device.status);
    line += " " + std::to_string(device.scans);
    line += " " + std::to_string(device.last_sev);
    return line;
}

}
}
