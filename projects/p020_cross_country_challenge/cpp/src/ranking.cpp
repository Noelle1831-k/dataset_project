#include "app.hpp"

#include <algorithm>

using namespace std;

static bool rankLess(const Vehicle &left, const Vehicle &right) {
    if (left.progress != right.progress) {
        return left.progress > right.progress;
    }
    if (left.finish_time != right.finish_time) {
        return left.finish_time < right.finish_time;
    }
    if (left.damage != right.damage) {
        return left.damage < right.damage;
    }
    return left.id < right.id;
}

vector<Vehicle> rankVehicles(const Race &race, int limit) {
    vector<Vehicle> ordered = race.vehicles;
    sort(ordered.begin(), ordered.end(), rankLess);
    if (limit >= 0 && static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

string formatRank(const Race &race, const vector<string> &args) {
    if (args.size() > 1) {
        return "ERR ARG_COUNT";
    }
    int limit = -1;
    if (args.size() == 1) {
        long long parsed = 0;
        if (!parseInteger(args[0], parsed)) {
            return "ERR TYPE";
        }
        if (parsed < 1 || parsed > 64) {
            return "ERR RANGE";
        }
        limit = static_cast<int>(parsed);
    }
    vector<Vehicle> ordered = rankVehicles(race, limit);
    string output = "RANK " + to_string(ordered.size()) + " " +
                    to_string(race.vehicles.size());
    for (size_t index = 0; index < ordered.size(); index += 1) {
        const Vehicle &vehicle = ordered[index];
        int finished = vehicle.finished != 0 ? 1 : 0;
        output += "\nRANK " + to_string(index + 1) + " " + vehicle.id + " " +
                  to_string(vehicle.progress) + " " +
                  to_string(vehicle.fuel) + " " +
                  to_string(vehicle.damage) + " " +
                  to_string(finished) + " " +
                  to_string(vehicle.finish_time);
    }
    return output;
}
