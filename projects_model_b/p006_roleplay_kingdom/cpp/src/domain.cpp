#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::domClamp(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

i64 engine::domPower(const Kingdom& kingdom) {
    return kingdom.troops * 3 + kingdom.gold / 10 + kingdom.food / 20 +
           kingdom.pop / 5 + kingdom.stability / 2 + kingdom.wall * 5;
}

Kingdom engine::domMakeKingdom(const string& kid, const string& name,
                               i64 gold, i64 food, i64 troops, i64 pop) {
    Kingdom kingdom;
    kingdom.kid = kid;
    kingdom.name = name;
    kingdom.gold = domClamp(gold, 0, MAX_RESOURCE);
    kingdom.food = domClamp(food, 0, MAX_RESOURCE);
    kingdom.troops = domClamp(troops, 0, MAX_RESOURCE);
    kingdom.pop = domClamp(pop, 1, MAX_POP);
    kingdom.stability = 50;
    return kingdom;
}
