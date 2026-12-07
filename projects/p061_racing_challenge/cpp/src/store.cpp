#include "app.hpp"

// Fixed track/vehicle catalogs and garage lookup helpers.

namespace store {

static const TrackRow TRACK_ROWS[] = {
    {"city", 900, 120},
    {"desert", 1120, 260},
    {"alpine", 1300, 200},
    {"coast", 1010, 150},
};

static const VehicleRow VEHICLE_ROWS[] = {
    {"bolt", 20, 90, 40},
    {"comet", -30, 130, 60},
    {"titan", 70, 80, 30},
    {"viper", -60, 160, 70},
};

bool trackRow(const std::string &name, TrackRow &out) {
    for (int i = 0; i < 4; i += 1) {
        if (TRACK_ROWS[i].id == name) {
            out = TRACK_ROWS[i];
            return true;
        }
    }
    return false;
}

bool vehicleRow(const std::string &name, VehicleRow &out) {
    for (int i = 0; i < 4; i += 1) {
        if (VEHICLE_ROWS[i].id == name) {
            out = VEHICLE_ROWS[i];
            return true;
        }
    }
    return false;
}

Driver newDriver(const std::string &id, const std::string &vehicle, int skill,
                 int consistency) {
    Driver drv;
    drv.id = id;
    drv.vehicle = vehicle;
    drv.skill = skill;
    drv.consistency = consistency;
    drv.boost = 0;
    drv.runs = 0;
    drv.best_total = NO_TIME;
    drv.best_lap = NO_TIME;
    drv.clean_laps = 0;
    return drv;
}

Garage newGarage() {
    return Garage();
}

Driver *findDriver(Garage &garage, const std::string &id) {
    for (std::size_t i = 0; i < garage.drivers.size(); i += 1) {
        if (garage.drivers[i].id == id) {
            return &garage.drivers[i];
        }
    }
    return NULL;
}

bool removeDriver(Garage &garage, const std::string &id) {
    for (std::size_t i = 0; i < garage.drivers.size(); i += 1) {
        if (garage.drivers[i].id == id) {
            garage.drivers.erase(garage.drivers.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

}
