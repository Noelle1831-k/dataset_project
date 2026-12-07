#include "common.h"

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int64_t dom_power(const Kingdom *kingdom) {
    return kingdom->troops * 3 + kingdom->gold / 10 + kingdom->food / 20 +
           kingdom->pop / 5 + kingdom->stability / 2 + kingdom->wall * 5;
}

Kingdom dom_make_kingdom(const char *kid, const char *name,
                         int64_t gold, int64_t food, int64_t troops, int64_t pop) {
    Kingdom kingdom;
    memset(&kingdom, 0, sizeof(kingdom));
    snprintf(kingdom.kid, sizeof(kingdom.kid), "%s", kid);
    snprintf(kingdom.name, sizeof(kingdom.name), "%s", name);
    kingdom.gold = dom_clamp(gold, 0, MAX_RESOURCE);
    kingdom.food = dom_clamp(food, 0, MAX_RESOURCE);
    kingdom.troops = dom_clamp(troops, 0, MAX_RESOURCE);
    kingdom.pop = dom_clamp(pop, 1, MAX_POP);
    kingdom.stability = 50;
    return kingdom;
}
