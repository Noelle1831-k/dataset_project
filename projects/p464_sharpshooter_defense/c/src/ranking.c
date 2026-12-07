#include "app.h"

static int distance_to(const Unit *unit, const Enemy *enemy) {
  int dx = unit->x - enemy->x;
  if (dx < 0) {
    dx = -dx;
  }
  int dy = unit->y - enemy->y;
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

Enemy *select_target(State *state, const Unit *unit) {
  Enemy *best = NULL;
  int best_dist = 0;
  for (int i = 0; i < state->enemy_count; i += 1) {
    Enemy *enemy = &state->enemies[i];
    int dist = distance_to(unit, enemy);
    if (dist > unit->reach) {
      continue;
    }
    if (best == NULL) {
      best = enemy;
      best_dist = dist;
      continue;
    }
    if (dist < best_dist || (dist == best_dist && enemy->id < best->id)) {
      best = enemy;
      best_dist = dist;
    }
  }
  return best;
}

int top_units(const State *state, int k, Unit *out, int cap) {
  int count = state->unit_count;
  if (count > cap) {
    count = cap;
  }
  for (int i = 0; i < count; i += 1) {
    out[i] = state->units[i];
  }
  for (int i = 1; i < count; i += 1) {
    Unit cur = out[i];
    int j = i - 1;
    while (j >= 0) {
      Unit *prev = &out[j];
      if (prev->kills > cur.kills) {
        break;
      }
      if (prev->kills == cur.kills) {
        int pa = acc_bps(prev);
        int ca = acc_bps(&cur);
        if (pa > ca) {
          break;
        }
        if (pa == ca && strcmp(prev->id, cur.id) < 0) {
          break;
        }
      }
      out[j + 1] = *prev;
      j -= 1;
    }
    out[j + 1] = cur;
  }
  if (k < count) {
    count = k;
  }
  return count;
}

void top_lines(const State *state, int k, Lines *out) {
  Unit picked[MAX_UNITS];
  int count = top_units(state, k, picked, MAX_UNITS);
  lines_put(out, "TOP %d", k);
  for (int i = 0; i < count; i += 1) {
    lines_put(out, "RANK %d %s KILLS=%d ACC=%d POWER=%d",
              i + 1, picked[i].id, picked[i].kills, acc_bps(&picked[i]),
              picked[i].power);
  }
}
