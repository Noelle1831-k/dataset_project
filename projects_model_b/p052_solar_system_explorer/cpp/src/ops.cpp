#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Mission &OperationEngine::required(const string &mid) {
    Mission *mission = registry_.find(mid);
    if (mission == nullptr) throw OpError("NOT_FOUND");
    return *mission;
}

void OperationEngine::record() {
    journal_.record(registry_.snapshot());
}

vector<string> OperationEngine::reserve_alerts(Mission &mission) {
    vector<string> lines;
    if (mission.fuel <= 20) {
        ++mission.alerts;
        lines.push_back("ALERT LOW_FUEL id=" + mission.mid + " fuel=" + to_string(mission.fuel));
    }
    if (mission.hull <= 20) {
        ++mission.alerts;
        lines.push_back("ALERT LOW_HULL id=" + mission.mid + " hull=" + to_string(mission.hull));
    }
    return lines;
}

vector<string> OperationEngine::init(const OptMap &options) {
    allow_only(options, {"id", "fuel", "hull", "credits", "at"});
    const string mid = mission_id(options);
    const i64 fuel = int_arg(options, "fuel", 0, 400);
    const i64 hull = int_arg(options, "hull", 1, 100);
    const i64 credits = int_arg(options, "credits", 0, 5000);
    vector<string> bodies;
    for (const auto &entry : BODIES) bodies.push_back(entry.first);
    const string at = enum_arg(options, "at", bodies, 10);
    if (registry_.find(mid) != nullptr) throw OpError("DUP");
    record();
    Mission mission;
    mission.mid = mid;
    mission.at = at;
    mission.fuel = fuel;
    mission.fuel_max = max<i64>(fuel, 40);
    mission.hull = hull;
    mission.hull_max = 100;
    mission.credits = credits;
    registry_.add(mission);
    return {"OK INIT id=" + mid + " at=" + at + " fuel=" + to_string(mission.fuel) + "/" +
            to_string(mission.fuel_max)};
}

vector<string> OperationEngine::move(const OptMap &options) {
    allow_only(options, {"id", "to"});
    const string mid = mission_id(options);
    vector<string> bodies;
    for (const auto &entry : BODIES) bodies.push_back(entry.first);
    const string target = enum_arg(options, "to", bodies, 10);
    Mission &mission = required(mid);
    const i64 cost = route_cost(mission.at, target);
    if (cost > mission.fuel) throw OpError("FUEL");
    const string origin = mission.at;
    record();
    mission.at = target;
    mission.fuel -= cost;
    vector<string> lines = {"OK MOVE id=" + mid + " from=" + origin + " to=" + target + " cost=" +
        to_string(cost) + " fuel=" + to_string(mission.fuel) + "/" + to_string(mission.fuel_max)};
    const vector<string> alerts = reserve_alerts(mission);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
    return lines;
}

vector<string> OperationEngine::scan(const OptMap &options) {
    allow_only(options, {"id", "mode"});
    const string mid = mission_id(options);
    vector<string> modes;
    for (const auto &entry : MODES) modes.push_back(entry.first);
    const string mode = enum_arg(options, "mode", modes, 6);
    Mission &mission = required(mid);
    if (mode == "DEEP" && mission.hull < 10) throw OpError("HULL");
    record();
    const i64 gain = scan_gain(mission.at, mode, mission.lab);
    mission.science += gain;
    ++mission.scans;
    const i64 damage = mode == "DEEP" ? deep_damage(mission.at) : 0;
    if (damage > 0) mission.hull = max<i64>(1, mission.hull - damage);
    vector<string> lines = {"OK SCAN id=" + mid + " body=" + mission.at + " mode=" + mode +
        " gain=" + to_string(gain) + " science=" + to_string(mission.science)};
    if (damage > 0) {
        lines.push_back("ALERT HULL_DAMAGE id=" + mid + " damage=" + to_string(damage) +
                        " hull=" + to_string(mission.hull) + "/" + to_string(mission.hull_max));
    }
    const vector<string> alerts = reserve_alerts(mission);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
    return lines;
}

vector<string> OperationEngine::upgrade(const OptMap &options) {
    allow_only(options, {"id", "module"});
    const string mid = mission_id(options);
    vector<string> modules;
    for (const auto &entry : UPGRADE_COSTS) modules.push_back(entry.first);
    const string module = enum_arg(options, "module", modules, 5);
    Mission &mission = required(mid);
    const i64 cost = UPGRADE_COSTS.at(module);
    if (mission.credits < cost) throw OpError("CREDITS");
    record();
    mission.credits -= cost;
    i64 level = mission.lab;
    if (module == "FUEL") {
        mission.fuel_max += 30;
        mission.fuel += 30;
        level = mission.fuel_max;
    } else if (module == "HULL") {
        const i64 gain = min<i64>(25, 150 - mission.hull_max);
        mission.hull_max += gain;
        mission.hull += gain;
        level = mission.hull_max;
    } else {
        ++mission.lab;
        level = mission.lab;
    }
    return {"OK UPGRADE id=" + mid + " module=" + module + " level=" + to_string(level) +
            " credits=" + to_string(mission.credits)};
}
