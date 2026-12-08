#include "common.h"

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int64_t dom_terrain_factor(const char *terrain) {
    if (strcmp(terrain, "plains") == 0) return 10000;
    if (strcmp(terrain, "forest") == 0) return 9000;
    if (strcmp(terrain, "hills") == 0) return 11000;
    if (strcmp(terrain, "desert") == 0) return 8000;
    return 0;
}

int64_t dom_stance_factor(const char *stance) {
    if (strcmp(stance, "assault") == 0) return 12000;
    if (strcmp(stance, "defend") == 0) return 10000;
    if (strcmp(stance, "flank") == 0) return 11500;
    return 0;
}

bool dom_valid_unit(const char *unit) {
    return strcmp(unit, "infantry") == 0 || strcmp(unit, "cavalry") == 0 ||
           strcmp(unit, "artillery") == 0;
}

bool dom_valid_stance(const char *stance) {
    return dom_stance_factor(stance) > 0;
}

int64_t dom_score(const Squad *squad) {
    int64_t raw = squad->strength * 10 + squad->wins * 25 - squad->losses * 15;
    return raw > 0 ? raw : 0;
}

void dom_reset_state(GameState *state, const char *terrain, int64_t supplies, int64_t morale) {
    memset(state, 0, sizeof(*state));
    strncpy(state->terrain, terrain, BF_NAME_MAX - 1);
    state->supplies = supplies;
    state->morale = morale;
    state->initialized = true;
}
