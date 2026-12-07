#include "app.hpp"

#include <algorithm>

namespace sg {
namespace mutations {

Outcome create_device(State& state, const std::string& id, int trust) {
    if (store::device_count(state) >= MAX_DEVICES) {
        return {false, "ERR LIMIT"};
    }
    if (store::find_device(state, id) != nullptr) {
        return {false, "ERR EXISTS"};
    }
    state.devices.push_back(store::make_device(id, trust));
    return {true, "OK DEVICE " + id + " " + std::to_string(trust)};
}

Outcome scan_device(State& state, const std::string& id, int severity, int duration) {
    Device* device = store::find_device(state, id);
    if (device == nullptr) {
        return {false, "ERR NOTFOUND"};
    }
    int gain = severity * 2 + duration / 50;
    device->risk = std::min(1000, device->risk + gain);
    int loss = severity / 3;
    device->trust = std::max(0, device->trust - loss);
    device->scans += 1;
    device->last_sev = severity;
    store::refresh_status(*device);
    std::string line = "OK SCAN " + id;
    line += " " + std::to_string(device->trust);
    line += " " + std::to_string(device->risk);
    line += " " + std::to_string(device->status);
    line += " " + std::to_string(device->scans);
    return {true, line};
}

Outcome patch_trust(State& state, const std::string& id, int delta) {
    Device* device = store::find_device(state, id);
    if (device == nullptr) {
        return {false, "ERR NOTFOUND"};
    }
    int adjusted = device->trust + delta;
    if (adjusted > 1000) {
        adjusted = 1000;
    } else if (adjusted < 0) {
        adjusted = 0;
    }
    device->trust = adjusted;
    store::refresh_status(*device);
    std::string line = "OK PATCH " + id;
    line += " " + std::to_string(device->trust);
    line += " " + std::to_string(device->risk);
    line += " " + std::to_string(device->status);
    return {true, line};
}

}
}
