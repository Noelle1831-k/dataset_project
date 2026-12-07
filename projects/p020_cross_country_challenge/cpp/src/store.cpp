#include "app.hpp"

using namespace std;

Vehicle::Vehicle()
    : id(), speed(0), fuel(0), grip(0), progress(0), damage(0),
      ticks(0), finished(0), finish_time(0) {
}

Vehicle::Vehicle(const string &vehicle_id, int vehicle_speed,
                 int vehicle_fuel, int vehicle_grip)
    : id(vehicle_id), speed(vehicle_speed), fuel(vehicle_fuel),
      grip(vehicle_grip), progress(0), damage(0), ticks(0),
      finished(0), finish_time(0) {
}

Race::Race()
    : initialized(false), track_len(0), clock(0), vehicles() {
}

void Race::initialize(int length) {
    initialized = true;
    track_len = length;
    clock = 0;
    vehicles.clear();
}

bool Race::add(const Vehicle &vehicle) {
    if (vehicles.size() >= static_cast<size_t>(MAX_VEHICLES)) {
        return false;
    }
    vehicles.push_back(vehicle);
    return true;
}

Vehicle *Race::get(const string &vehicle_id) {
    for (size_t index = 0; index < vehicles.size(); index += 1) {
        if (vehicles[index].id == vehicle_id) {
            return &vehicles[index];
        }
    }
    return nullptr;
}

const Vehicle *Race::get(const string &vehicle_id) const {
    for (size_t index = 0; index < vehicles.size(); index += 1) {
        if (vehicles[index].id == vehicle_id) {
            return &vehicles[index];
        }
    }
    return nullptr;
}
