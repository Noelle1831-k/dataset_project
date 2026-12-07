#include "app.hpp"

using namespace std;

Store::Store() {
    reset();
}

void Store::reset() {
    initialized = false;
    surface = 0;
    weather = 0;
    length = 0;
    vehicles.clear();
}

int Store::stage_seed() const {
    if (!initialized) {
        return 1;
    }
    long long value = static_cast<long long>(surface) * 7 + weather * 13 + 1;
    value = (value * 104729) % 2147483647LL;
    return static_cast<int>(value);
}

int Store::segments_cap() const {
    if (!initialized) {
        return 0;
    }
    int cap = length / SEGMENT_METRES;
    if (cap < 1) {
        cap = 1;
    }
    return cap;
}

int Store::find(const string &vid) const {
    for (size_t i = 0; i < vehicles.size(); i += 1) {
        if (vehicles[i].vid == vid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Store::add(const Vehicle &vehicle) {
    if (static_cast<int>(vehicles.size()) >= CAPACITY) {
        return false;
    }
    vehicles.push_back(vehicle);
    return true;
}

bool Store::remove(const string &vid) {
    int index = find(vid);
    if (index < 0) {
        return false;
    }
    vehicles.erase(vehicles.begin() + index);
    return true;
}

int seed_hash(const string &vid) {
    long long h = 0;
    for (size_t i = 0; i < vid.size(); i += 1) {
        h = (h * 31 + vid[i]) % 2147483647LL;
    }
    return static_cast<int>(h);
}
