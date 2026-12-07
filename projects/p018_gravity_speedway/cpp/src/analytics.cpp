#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int lower_median(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> keys = values;
    sort(keys.begin(), keys.end());
    int index = static_cast<int>((keys.size() - 1) / 2);
    return keys[index];
}

int mean_of(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int finished_count(const RaceState &state) {
    int count = 0;
    for (const auto &entry : state.vehicles) {
        if (entry.second.status == "FINISHED") {
            count += 1;
        }
    }
    return count;
}

Lines apply_stats(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 0)) {
        return {"ERR ARGS"};
    }
    int count = static_cast<int>(state.vehicles.size());
    int sum_pos = 0;
    int sum_speed = 0;
    int sum_energy = 0;
    vector<int> positions;
    for (const auto &entry : state.vehicles) {
        const Vehicle &veh = entry.second;
        sum_pos += veh.pos;
        sum_speed += veh.speed;
        sum_energy += veh.energy;
        positions.push_back(veh.pos);
    }
    int mean_speed = mean_of(sum_speed, count);
    int median_pos = lower_median(positions);
    string line = "STATS " + to_string(count) + " " + to_string(sum_pos) + " " +
                  to_string(mean_speed) + " " + to_string(median_pos) + " " +
                  leader_id(state) + " " + to_string(finished_count(state)) + " " +
                  to_string(sum_energy) + " " + to_string(state.hazards.size()) + " " +
                  to_string(state.tick);
    return {line};
}
