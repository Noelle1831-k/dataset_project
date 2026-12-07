#include "app.hpp"

using namespace std;

string runStats(const Battle &battle, const vector<string> &args) {
    string team = parseStats(args);
    vector<const Character *> units;
    for (const Character &unit : battle.chars) {
        if (team == "ALL" || unit.team == team[0]) {
            units.push_back(&unit);
        }
    }
    int count = static_cast<int>(units.size());
    int alive = 0;
    long long total_hp = 0;
    long long total_power = 0;
    const Character *best = nullptr;
    for (const Character *unit : units) {
        if (unit->hp > 0) {
            alive += 1;
            if (best == nullptr || unit->power() > best->power()
                || (unit->power() == best->power() && unit->id < best->id)) {
                best = unit;
            }
        }
        total_hp += unit->hp;
        total_power += unit->power();
    }
    long long avg_hp = count == 0 ? 0 : total_hp / count;
    long long avg_power = count == 0 ? 0 : total_power / count;
    string best_id = best == nullptr ? "-" : best->id;
    return "OK STATS " + to_string(count) + " " + to_string(alive) + " "
        + to_string(total_hp) + " " + to_string(avg_hp) + " "
        + to_string(avg_power) + " " + best_id;
}
