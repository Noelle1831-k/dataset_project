#include "app.h"

void state_init(State *state) {
  state->inited = false;
  state->w = 0;
  state->h = 0;
  state->base_hp = 0;
  state->base_max = 0;
  state->credits = 0;
  state->tick = 0;
  state->spawn_index = 0;
  state->next_enemy = 1;
  state->shots = 0;
  state->hits = 0;
  state->kills = 0;
  state->leaks = 0;
  state->unit_count = 0;
  state->enemy_count = 0;
}

void state_reset(State *state, int w, int h, int hp, int credits) {
  state_init(state);
  state->inited = true;
  state->w = w;
  state->h = h;
  state->base_hp = hp;
  state->base_max = hp;
  state->credits = credits;
}

void state_clone(const State *src, State *dst) {
  *dst = *src;
}

Unit *find_unit(State *state, const char *uid) {
  if (uid == NULL) {
    return NULL;
  }
  for (int i = 0; i < state->unit_count; i += 1) {
    if (strcmp(state->units[i].id, uid) == 0) {
      return &state->units[i];
    }
  }
  return NULL;
}

Enemy *find_enemy(State *state, int eid) {
  for (int i = 0; i < state->enemy_count; i += 1) {
    if (state->enemies[i].id == eid) {
      return &state->enemies[i];
    }
  }
  return NULL;
}

bool tile_taken(const State *state, int x, int y) {
  for (int i = 0; i < state->unit_count; i += 1) {
    if (state->units[i].x == x && state->units[i].y == y) {
      return true;
    }
  }
  return false;
}

bool at_capacity(const State *state) {
  return state->unit_count >= MAX_UNITS;
}
