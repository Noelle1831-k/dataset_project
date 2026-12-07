#include "app.hpp"

#include <cstdlib>

int distance_to(const Unit& unit, const Enemy& enemy) {
  int dx = unit.x - enemy.x;
  if (dx < 0) {
    dx = -dx;
  }
  int dy = unit.y - enemy.y;
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

Enemy *select_target(State& state, const Unit& unit) {
  Enemy *best = NULL;
  int best_dist = 0;
  for (size_t i = 0; i < state.enemies.size(); i += 1) {
    Enemy& enemy = state.enemies[i];
    int dist = distance_to(unit, enemy);
    if (dist > unit.reach) {
      continue;
    }
    if (best == NULL) {
      best = &enemy;
      best_dist = dist;
      continue;
    }
    if (dist < best_dist || (dist == best_dist && enemy.id < best->id)) {
      best = &enemy;
      best_dist = dist;
    }
  }
  return best;
}

bool better_unit(const Unit& prev, const Unit& cur) {
  if (prev.kills != cur.kills) {
    return prev.kills > cur.kills;
  }
  int pa = acc_bps(prev);
  int ca = acc_bps(cur);
  if (pa != ca) {
    return pa > ca;
  }
  return prev.id < cur.id;
}

std::vector<Unit> top_units(const State& state, int k) {
  std::vector<Unit> ranked;
  for (size_t i = 0; i < state.units.size(); i += 1) {
    ranked.push_back(state.units[i]);
  }
  for (size_t i = 1; i < ranked.size(); i += 1) {
    Unit cur = ranked[i];
    int j = static_cast<int>(i) - 1;
    while (j >= 0) {
      Unit& prev = ranked[j];
      if (better_unit(prev, cur)) {
        break;
      }
      ranked[j + 1] = prev;
      j -= 1;
    }
    ranked[j + 1] = cur;
  }
  if (k < static_cast<int>(ranked.size())) {
    ranked.resize(k);
  }
  return ranked;
}

std::vector<std::string> top_lines(const State& state, int k) {
  std::vector<std::string> lines;
  char head[32];
  snprintf(head, sizeof(head), "TOP %d", k);
  lines.push_back(std::string(head));
  std::vector<Unit> picked = top_units(state, k);
  for (size_t i = 0; i < picked.size(); i += 1) {
    char buf[160];
    snprintf(buf, sizeof(buf), "RANK %d %s KILLS=%d ACC=%d POWER=%d",
             static_cast<int>(i) + 1, picked[i].id.c_str(), picked[i].kills,
             acc_bps(picked[i]), picked[i].power);
    lines.push_back(std::string(buf));
  }
  return lines;
}
