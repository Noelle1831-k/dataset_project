#include "app.hpp"

#include <algorithm>

using namespace std;

string addVehicle(Race &race, History &history,
                  const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR ID";
    }
    long long speed = 0;
    long long fuel = 0;
    long long grip = 0;
    if (!parseInteger(args[1], speed) || !parseInteger(args[2], fuel) ||
        !parseInteger(args[3], grip)) {
        return "ERR TYPE";
    }
    if (speed < 10 || speed > 300 || fuel < 10 || fuel > 1000) {
        return "ERR RANGE";
    }
    if (grip < 1 || grip > 100) {
        return "ERR RANGE";
    }
    if (race.get(args[0]) != nullptr) {
        return "ERR DUPLICATE";
    }
    if (race.vehicles.size() >= static_cast<size_t>(MAX_VEHICLES)) {
        return "ERR CAPACITY";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }
    Vehicle vehicle(args[0], static_cast<int>(speed),
                    static_cast<int>(fuel), static_cast<int>(grip));
    race.add(vehicle);
    return "OK ADD " + args[0];
}

string stepVehicle(Race &race, History &history,
                   const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG_COUNT";
    }
    long long throttle = 0;
    if (!parseInteger(args[1], throttle)) {
        return "ERR TYPE";
    }
    if (throttle < 0 || throttle > 100) {
        return "ERR RANGE";
    }
    Vehicle *vehicle = race.get(args[0]);
    if (vehicle == nullptr) {
        return "ERR UNKNOWN";
    }
    if (vehicle->finished != 0) {
        return "ERR FINISHED";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }

    int bp = terrainBp(vehicle->progress);
    long long base = static_cast<long long>(vehicle->speed) * throttle * bp *
                     (50 + vehicle->grip);
    long long distance = base / 100000000LL;
    distance = distance * (120 - vehicle->damage) / 120;
    long long need = throttle / 10 + distance / 25 + 1;
    long long shortage = 0;
    if (vehicle->fuel >= need) {
        vehicle->fuel -= static_cast<int>(need);
    } else if (vehicle->fuel > 0) {
        distance = distance / 2;
        vehicle->fuel = 0;
        shortage = 1;
    } else {
        distance = distance / 4;
        if (throttle > 0) {
            shortage = 1;
        }
    }

    long long risk = throttle * (10000 - bp) / 10000;
    long long gain = (risk * (100 - vehicle->grip) / 100) / 6 + shortage;
    vehicle->damage = min(100, vehicle->damage + static_cast<int>(gain));
    vehicle->progress = min(race.track_len,
                            vehicle->progress + static_cast<int>(distance));
    vehicle->ticks += 1;
    race.clock += 1;
    if (vehicle->progress >= race.track_len) {
        vehicle->progress = race.track_len;
        vehicle->finished = 1;
        vehicle->finish_time = race.clock;
    }
    int finished = vehicle->finished != 0 ? 1 : 0;
    return "OK STEP " + args[0] + " " + to_string(distance) + " " +
           to_string(vehicle->progress) + " " + to_string(vehicle->fuel) +
           " " + to_string(vehicle->damage) + " " + to_string(finished);
}
