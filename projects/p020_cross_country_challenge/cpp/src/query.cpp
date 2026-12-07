#include "app.hpp"

using namespace std;

static bool validQueryArity(const vector<string> &args) {
    return args.size() == 1;
}

static int finishFlag(const Vehicle &vehicle) {
    return vehicle.finished != 0 ? 1 : 0;
}

string queryVehicle(const Race &race, const vector<string> &args) {
    if (!validQueryArity(args)) {
        return "ERR ARG_COUNT";
    }
    const Vehicle *vehicle = race.get(args[0]);
    if (vehicle == nullptr) {
        return "ERR UNKNOWN";
    }
    int terrain = terrainCode(vehicle->progress);
    int finished = finishFlag(*vehicle);
    return "STATE " + vehicle->id + " " + to_string(vehicle->progress) + " " +
           to_string(vehicle->fuel) + " " + to_string(vehicle->damage) + " " +
           to_string(vehicle->ticks) + " " + to_string(finished) + " " +
           to_string(vehicle->finish_time) + " " + to_string(terrain);
}
