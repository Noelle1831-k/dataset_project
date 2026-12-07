#include "app.hpp"

using namespace std;

string formatStats(const Race &race) {
    size_t count = race.vehicles.size();
    int finished = 0;
    long long total_progress = 0;
    long long total_damage = 0;
    long long total_fuel = 0;
    for (size_t index = 0; index < race.vehicles.size(); index += 1) {
        const Vehicle &vehicle = race.vehicles[index];
        if (vehicle.finished != 0) {
            finished += 1;
        }
        total_progress += vehicle.progress;
        total_damage += vehicle.damage;
        total_fuel += vehicle.fuel;
    }
    vector<Vehicle> ordered = rankVehicles(race, -1);
    string leader = "-";
    if (!ordered.empty()) {
        leader = ordered[0].id;
    }
    long long avg_progress = count > 0 ? total_progress / count : 0;
    long long avg_damage = count > 0 ? total_damage / count : 0;
    long long avg_fuel = count > 0 ? total_fuel / count : 0;
    return "STATS " + to_string(count) + " " + to_string(finished) + " " +
           leader + " " + to_string(avg_progress) + " " +
           to_string(avg_damage) + " " + to_string(avg_fuel) + " " +
           to_string(race.clock);
}
