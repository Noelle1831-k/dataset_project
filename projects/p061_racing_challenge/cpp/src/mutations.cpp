#include "app.hpp"

// Validated state transitions for setup, tuning and race execution.

namespace mutations {

std::string doInit(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    std::string track;
    if (!parser::parseTrack(tokens[1], track)) {
        return "ERR BAD_TRACK";
    }
    int laps = 0;
    if (!parser::parseInt(tokens[2], 1, 50, laps)) {
        return "ERR BAD_LAPS";
    }
    garage.track = track;
    garage.laps = laps;
    garage.drivers.clear();
    garage.snapshots.clear();
    return "OK INIT " + track + " " + std::to_string(laps);
}

std::string doAdd(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    if (!garage.hasRace()) {
        return "ERR NO_RACE";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    std::string vehicle;
    if (!parser::parseVehicle(tokens[2], vehicle)) {
        return "ERR BAD_VEHICLE";
    }
    int skill = 0;
    if (!parser::parseInt(tokens[3], 0, 100, skill)) {
        return "ERR BAD_SKILL";
    }
    int consistency = 0;
    if (!parser::parseInt(tokens[4], 0, 100, consistency)) {
        return "ERR BAD_CONSISTENCY";
    }
    if (store::findDriver(garage, did) != NULL) {
        return "ERR DUP_ID";
    }
    if (garage.drivers.size() >= static_cast<std::size_t>(MAX_DRIVERS)) {
        return "ERR CAPACITY";
    }
    history::push(garage);
    garage.drivers.push_back(store::newDriver(did, vehicle, skill, consistency));
    return "OK ADD " + did + " " + vehicle;
}

std::string doTune(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    Driver *drv = store::findDriver(garage, did);
    if (drv == NULL) {
        return "ERR NOT_FOUND";
    }
    int skill = 0;
    if (!parser::parseInt(tokens[2], 0, 100, skill)) {
        return "ERR BAD_SKILL";
    }
    int consistency = 0;
    if (!parser::parseInt(tokens[3], 0, 100, consistency)) {
        return "ERR BAD_CONSISTENCY";
    }
    history::push(garage);
    drv->skill = skill;
    drv->consistency = consistency;
    return "OK TUNE " + did + " " + std::to_string(skill) + " " +
           std::to_string(consistency);
}

std::string doBoost(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    Driver *drv = store::findDriver(garage, did);
    if (drv == NULL) {
        return "ERR NOT_FOUND";
    }
    int amount = 0;
    if (!parser::parseInt(tokens[2], 1, 100, amount)) {
        return "ERR BAD_AMOUNT";
    }
    VehicleRow row;
    store::vehicleRow(drv->vehicle, row);
    history::push(garage);
    int total = drv->boost + amount;
    if (total > row.capacity) {
        total = row.capacity;
    }
    drv->boost = total;
    return "OK BOOST " + did + " " + std::to_string(total);
}

SimResult simulateLaps(const TrackRow &track, const VehicleRow &row,
                       const Driver &drv, int laps) {
    int seed = 0;
    for (std::size_t i = 0; i < drv.id.size(); i += 1) {
        seed = (seed * 31 + drv.id[i]) % 997;
    }
    SimResult result;
    result.energy = drv.boost;
    result.total = 0;
    result.best = NO_TIME;
    result.clean = 0;
    int lap = 1;
    while (lap <= laps) {
        int lap_ms = track.base_ms + row.pace + (100 - drv.skill) * 3;
        int drift = (lap * 37 + seed) % (101 - drv.consistency);
        lap_ms += drift * 2;
        int used = 0;
        if (result.energy >= 20 && lap % 2 == 1) {
            result.energy -= 20;
            used = 1;
            lap_ms -= row.power;
        }
        if (lap_ms < 60) {
            lap_ms = 60;
        }
        int hazard = (lap * 131 + seed * 7 + track.hazard_bp) % 1000;
        if (hazard < track.hazard_bp && used == 0) {
            lap_ms += 80 + track.hazard_bp / 4;
        } else {
            result.clean += 1;
        }
        result.total += lap_ms;
        if (result.best < 0 || lap_ms < result.best) {
            result.best = lap_ms;
        }
        lap += 1;
    }
    return result;
}

std::string doRun(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    if (!garage.hasRace()) {
        return "ERR NO_RACE";
    }
    Driver *drv = store::findDriver(garage, did);
    if (drv == NULL) {
        return "ERR NOT_FOUND";
    }
    TrackRow track;
    VehicleRow row;
    store::trackRow(garage.track, track);
    store::vehicleRow(drv->vehicle, row);
    history::push(garage);
    SimResult sim = simulateLaps(track, row, *drv, garage.laps);
    drv->boost = sim.energy;
    drv->runs += 1;
    drv->clean_laps += sim.clean;
    if (drv->best_total < 0 || sim.total < drv->best_total) {
        drv->best_total = sim.total;
    }
    if (drv->best_lap < 0 || sim.best < drv->best_lap) {
        drv->best_lap = sim.best;
    }
    return "OK RUN " + did + " " + std::to_string(sim.total) + " " +
           std::to_string(sim.best) + " " + std::to_string(sim.clean);
}

std::string doDrop(Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    if (store::findDriver(garage, did) == NULL) {
        return "ERR NOT_FOUND";
    }
    history::push(garage);
    store::removeDriver(garage, did);
    return "OK DROP " + did;
}

}
