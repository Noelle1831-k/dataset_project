#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> kTypes = {"shop", "tavern", "tower", "park", "shrine"};
static const vector<Cost> kCosts = {
    {180, 80, 60}, {150, 50, 100}, {220, 180, 140}, {100, 40, 120}, {260, 200, 80},
};

const vector<string>& engine::dom_types() {
    return kTypes;
}

const Cost& engine::dom_type_cost(const string& type) {
    for (size_t index = 0; index < kTypes.size(); ++index) {
        if (kTypes[index] == type) {
            return kCosts[index];
        }
    }
    return kCosts[0];
}

Cost engine::dom_build_cost(const string& type, i64 tier) {
    const Cost& base = dom_type_cost(type);
    return {base.gold * tier, base.mana * tier, base.wood * tier};
}

Cost engine::dom_upgrade_cost(const string& type, i64 next_tier) {
    const Cost& base = dom_type_cost(type);
    return {(base.gold * next_tier) / 2, (base.mana * next_tier) / 2,
            (base.wood * next_tier) / 2};
}

Building engine::dom_make_building(const string& id, const string& type, i64 tier,
                                   i64 x, i64 y, i64 tick, const Cost& cost) {
    Building item;
    item.id = id;
    item.type = type;
    item.tier = tier;
    item.x = x;
    item.y = y;
    item.built_tick = tick;
    item.invested_gold = cost.gold;
    item.invested_mana = cost.mana;
    item.invested_wood = cost.wood;
    return item;
}

i64 engine::dom_value(const Building& item) {
    i64 type_value = 40;
    if (item.type == "tavern") type_value = 35;
    if (item.type == "tower") type_value = 55;
    if (item.type == "park") type_value = 30;
    if (item.type == "shrine") type_value = 50;
    return item.tier * 100 + type_value + (item.x + item.y) / 2;
}

pair<i64, i64> engine::dom_upkeep(const Building& item) {
    return {item.tier * 3 + 2, item.tier * 2 + 1};
}

Rates engine::dom_rates(const Building& item) {
    i64 gold = 0, mana = 0, wood = 0, joy = 0;
    if (item.type == "shop") { gold = 12; mana = 2; }
    if (item.type == "tavern") { gold = 8; wood = 2; joy = 15; }
    if (item.type == "tower") { mana = 6; }
    if (item.type == "park") { gold = 3; wood = 5; joy = 25; }
    if (item.type == "shrine") { gold = 2; mana = 10; joy = 10; }
    return {gold * item.tier, mana * item.tier, wood * item.tier, joy * item.tier};
}

i64 engine::dom_capacity(const vector<Building>& items) {
    i64 capacity = 24;
    for (const Building& item : items) {
        if (item.type == "shop" || item.type == "tavern" || item.type == "park") {
            capacity += item.tier * 4;
        }
    }
    return capacity;
}

i64 engine::dom_prosperity(const TownState& state, const vector<Building>& items) {
    i64 stock = (state.gold + state.mana + state.wood) / 2;
    i64 values = 0;
    for (const Building& item : items) {
        values += dom_value(item) * 3;
    }
    return stock + state.population * 20 + state.happiness / 10 + values;
}
