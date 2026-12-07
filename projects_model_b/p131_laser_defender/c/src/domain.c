#include "common.h"

Enemy dom_make(const char *ident, int hp, int armor, int lane, int speed) {
 Enemy enemy; memset(&enemy, 0, sizeof(enemy)); snprintf(enemy.ident, sizeof(enemy.ident), "%s", ident);
 enemy.hp = enemy.max_hp = hp; enemy.armor = armor; enemy.lane = lane; enemy.speed = speed; enemy.distance = 12 + lane;
 return enemy;
}

State dom_reset(const char *sector, int difficulty) {
 State state; memset(&state, 0, sizeof(state)); snprintf(state.sector, sizeof(state.sector), "%s", sector);
 state.difficulty = difficulty; state.initialized = true; state.hull = 100; state.laser = 1; state.shield_level = 1;
 return state;
}

void dom_apply_salvage(State *state) {
 state->laser = state->kills / 3 + 1; if (state->laser > 5) state->laser = 5;
 state->shield_level = state->kills / 5 + 1; if (state->shield_level > 3) state->shield_level = 3;
}

int dom_absorb(State *state, int raw) {
 int absorbed = state->barrier < raw ? state->barrier : raw;
 state->barrier -= absorbed;
 state->hull -= raw - absorbed;
 if (state->hull < 0) state->hull = 0;
 return absorbed;
}

bool dom_active(const State *state) { return state->initialized && !state->game_over; }
