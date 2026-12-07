#include "app.hpp"

State make_state() {
  State state;
  state.inited = false;
  state.w = 0;
  state.h = 0;
  state.base_hp = 0;
  state.base_max = 0;
  state.credits = 0;
  state.tick = 0;
  state.spawn_index = 0;
  state.next_enemy = 1;
  state.shots = 0;
  state.hits = 0;
  state.kills = 0;
  state.leaks = 0;
  return state;
}

State clone_state(const State& src) {
  State copy = src;
  copy.units.clear();
  for (size_t i = 0; i < src.units.size(); i += 1) {
    copy.units.push_back(src.units[i]);
  }
  copy.enemies.clear();
  for (size_t i = 0; i < src.enemies.size(); i += 1) {
    copy.enemies.push_back(src.enemies[i]);
  }
  return copy;
}

void reset_state(State& state, int w, int h, int hp, int credits) {
  state.inited = true;
  state.w = w;
  state.h = h;
  state.base_hp = hp;
  state.base_max = hp;
  state.credits = credits;
  state.tick = 0;
  state.spawn_index = 0;
  state.next_enemy = 1;
  state.shots = 0;
  state.hits = 0;
  state.kills = 0;
  state.leaks = 0;
  state.units.clear();
  state.enemies.clear();
}

Unit *find_unit(State& state, const std::string& uid) {
  for (size_t i = 0; i < state.units.size(); i += 1) {
    if (state.units[i].id == uid) {
      return &state.units[i];
    }
  }
  return NULL;
}

Enemy *find_enemy(State& state, int eid) {
  for (size_t i = 0; i < state.enemies.size(); i += 1) {
    if (state.enemies[i].id == eid) {
      return &state.enemies[i];
    }
  }
  return NULL;
}

bool tile_taken(const State& state, int x, int y) {
  for (size_t i = 0; i < state.units.size(); i += 1) {
    if (state.units[i].x == x && state.units[i].y == y) {
      return true;
    }
  }
  return false;
}

bool at_capacity(const State& state) {
  return static_cast<int>(state.units.size()) >= MAX_UNITS;
}
