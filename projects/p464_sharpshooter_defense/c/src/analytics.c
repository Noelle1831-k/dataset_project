#include "app.h"

int acc_bps(const Unit *unit) {
  if (unit->shots <= 0) {
    return 0;
  }
  return unit->hits * 10000 / unit->shots;
}

int mean_kills(const State *state) {
  if (state->unit_count == 0) {
    return 0;
  }
  return state->kills / state->unit_count;
}

int median_kills(const State *state) {
  int values[MAX_UNITS];
  int count = state->unit_count;
  if (count == 0) {
    return 0;
  }
  for (int i = 0; i < count; i += 1) {
    values[i] = state->units[i].kills;
  }
  for (int i = 1; i < count; i += 1) {
    int cur = values[i];
    int j = i - 1;
    while (j >= 0 && values[j] > cur) {
      values[j + 1] = values[j];
      j -= 1;
    }
    values[j + 1] = cur;
  }
  return values[(count - 1) / 2];
}

void stats_lines(const State *state, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  int rate = 0;
  if (state->shots > 0) {
    rate = state->hits * 10000 / state->shots;
  }
  lines_put(out,
            "STATS UNITS=%d SHOTS=%d HITS=%d KILLS=%d LEAKS=%d ACC=%d CREDITS=%d "
            "BASE=%d TICK=%d AVG=%d MEDIAN=%d",
            state->unit_count, state->shots, state->hits, state->kills,
            state->leaks, rate, state->credits, state->base_hp, state->tick,
            mean_kills(state), median_kills(state));
}

void rifle_table_lines(Lines *out) {
  lines_put(out, "ARSENAL %d", 3);
  for (int i = 0; i < 3; i += 1) {
    lines_put(out, "RIFLE %s POWER=%d RANGE=%d ACC=%d COST=%d",
              RIFLES[i].name, RIFLES[i].power, RIFLES[i].reach,
              RIFLES[i].acc, RIFLES[i].cost);
  }
}
