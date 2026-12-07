#include "app.hpp"

namespace sg {
namespace query {

std::vector<Device*> at_risk(State& state, int minimum_risk) {
    std::vector<Device*> selected;
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        if (state.devices[i].risk >= minimum_risk) {
            selected.push_back(&state.devices[i]);
        }
    }
    return selected;
}

std::vector<Device*> all_devices(State& state) {
    std::vector<Device*> selected;
    selected.reserve(state.devices.size());
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        selected.push_back(&state.devices[i]);
    }
    return selected;
}

int count_status(const State& state, int status) {
    int matched = 0;
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        if (state.devices[i].status == status) {
            matched += 1;
        }
    }
    return matched;
}

}
}
