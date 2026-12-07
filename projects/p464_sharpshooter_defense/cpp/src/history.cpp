#include "app.hpp"

void history_clear(History& history) {
  history.frames.clear();
}

int history_depth(const History& history) {
  return static_cast<int>(history.frames.size());
}

void history_push(History& history, const State& state) {
  if (static_cast<int>(history.frames.size()) >= MAX_HISTORY) {
    history.frames.erase(history.frames.begin());
  }
  history.frames.push_back(clone_state(state));
}

bool history_rollback(History& history, State& state) {
  if (history.frames.empty()) {
    return false;
  }
  State frame = history.frames.back();
  history.frames.pop_back();
  state.inited = frame.inited;
  state.w = frame.w;
  state.h = frame.h;
  state.base_hp = frame.base_hp;
  state.base_max = frame.base_max;
  state.credits = frame.credits;
  state.tick = frame.tick;
  state.spawn_index = frame.spawn_index;
  state.next_enemy = frame.next_enemy;
  state.units = frame.units;
  state.enemies = frame.enemies;
  state.shots = frame.shots;
  state.hits = frame.hits;
  state.kills = frame.kills;
  state.leaks = frame.leaks;
  return true;
}
