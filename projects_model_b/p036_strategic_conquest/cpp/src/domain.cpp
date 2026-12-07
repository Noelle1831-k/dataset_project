#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> TERRAINS = {"plains", "hills", "forest", "fortress"};
}

Province engine::build_province(int index) {
    Province province;
    province.pid = "P" + to_string(index);
    province.index = index;
    province.terrain = TERRAINS[static_cast<size_t>((index - 1) % 4)];
    province.owner = "none";
    province.garrison = 6 + (index % 4) * 2;
    province.value = 5 + (index * 3) % 9;
    return province;
}

i64 engine::terrain_bonus(const string &terrain, bool defense) {
    static const map<string, pair<i64, i64>> BONUS = {
        {"plains", {3, 1}}, {"hills", {1, 3}}, {"forest", {2, 2}}, {"fortress", {0, 5}}};
    auto found = BONUS.find(terrain);
    if (found == BONUS.end()) return 0;
    return defense ? found->second.second : found->second.first;
}

string engine::province_status(const Province &province) {
    return province.owner == "none" ? "neutral" : "held";
}

i64 engine::attack_power(const Army &army, const Province &province) {
    return army.strength * 2 + terrain_bonus(province.terrain, false);
}

i64 engine::defense_power(const Province &province) {
    return province.garrison * 2 + terrain_bonus(province.terrain, true);
}
