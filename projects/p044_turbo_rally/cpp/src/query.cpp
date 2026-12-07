#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

static const vector<string> STATUS_NAMES = {"ready", "racing", "finished", "retired"};

string status_name(const Vehicle &vehicle) {
    int code = vehicle.status;
    if (code < 0 || code >= static_cast<int>(STATUS_NAMES.size())) {
        return "unknown";
    }
    return STATUS_NAMES[static_cast<size_t>(code)];
}

bool is_active(const Vehicle &vehicle) {
    return vehicle.status == RACING || vehicle.status == READY;
}

int progress(const Vehicle &vehicle, int cap) {
    if (cap <= 0) {
        return 0;
    }
    long long value = static_cast<long long>(vehicle.done) * 10000 / cap;
    if (value > 10000) {
        return 10000;
    }
    return static_cast<int>(value);
}

string describe(const Vehicle &vehicle) {
    return "VEH " + vehicle.vid + " " + vehicle.name + " " +
           to_string(vehicle.power) + " " + to_string(vehicle.mass) + " " +
           to_string(vehicle.tire) + " " + to_string(vehicle.damage) + " " +
           to_string(vehicle.done) + " " + to_string(vehicle.total_ms) + " " +
           status_name(vehicle);
}

vector<string> do_query(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 2, 2)) {
        return {ERR_ARGS};
    }
    if (!parse_word(tokens[1], VID_MAX)) {
        return {ERR_ID};
    }
    int index = store.find(tokens[1]);
    if (index < 0) {
        return {ERR_NOENT};
    }
    return {describe(store.vehicles[static_cast<size_t>(index)])};
}

vector<string> list_ready(const Store &store) {
    vector<string> out;
    for (size_t i = 0; i < store.vehicles.size(); i += 1) {
        if (store.vehicles[i].status == READY) {
            out.push_back(store.vehicles[i].vid);
        }
    }
    return out;
}

int retired_count(const Store &store) {
    int total = 0;
    for (size_t i = 0; i < store.vehicles.size(); i += 1) {
        if (store.vehicles[i].status == RETIRED) {
            total += 1;
        }
    }
    return total;
}
