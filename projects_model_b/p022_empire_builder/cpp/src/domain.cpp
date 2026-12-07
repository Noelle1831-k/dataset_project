#include "common.hpp"
using namespace std;
using namespace engine;

const BuildSpec &engine::dom_spec(const string &kind) {
    static const unordered_map<string, BuildSpec> specs = {
        {"farm", {150, 100, 30, 40, 0}},
        {"mine", {250, 60, 50, 0, 60}},
        {"barracks", {300, 200, 80, 0, 0}},
    };
    return specs.at(kind);
}

bool engine::dom_valid_id(const string &value) {
    if (value.empty() || value.size() > 8) return false;
    for (char raw : value) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (!isalnum(ch) && ch != '_') return false;
    }
    return true;
}

bool engine::dom_valid_type(const string &value) {
    return value == "farm" || value == "mine" || value == "barracks";
}

Building engine::dom_make_building(const string &build_id, const string &kind, i64 turn) {
    Building item;
    item.id = build_id;
    item.type = kind;
    item.level = 1;
    item.built_turn = turn;
    return item;
}

i64 engine::dom_building_score(const Building &building) {
    return dom_spec(building.type).score + static_cast<i64>(building.level) * 10;
}

i64 engine::dom_raid_defense(const string &target) {
    i64 total = 0;
    for (char raw : target) total += static_cast<unsigned char>(raw);
    return 25 + (total * 17 + static_cast<i64>(target.size()) * 31) % 150;
}
