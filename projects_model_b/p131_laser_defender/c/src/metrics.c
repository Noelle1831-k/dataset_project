#include "common.h"

static int accuracy(const State *state) { return state->shots ? state->hits * 10000 / state->shots : 0; }

void met_state(const State *state, char *out) {
 snprintf(out, LINE_LEN, "STATE sector=%s difficulty=%d tick=%d hull=%d barrier=%d charges=%d laser=%d shield=%d score=%d enemies=%d game=%s",
  state->sector, state->difficulty, state->tick, state->hull, state->barrier, state->charges, state->laser, state->shield_level,
  state->score, state->enemy_count, state->game_over ? "DOWN" : "ACTIVE");
}

void met_score(const State *state, char *out) {
 snprintf(out, LINE_LEN, "SCORE points=%d kills=%d breaches=%d shots=%d hits=%d accuracy_bp=%d",
  state->score, state->kills, state->breaches, state->shots, state->hits, accuracy(state));
}

void met_stats(const State *state, char *out) {
 int values[MAX_ENEMIES], count = 0, total = 0, pressure = srch_pressure(state), fragile = 0, top = srch_top_threat(state);
 for (int i = 0; i < state->enemy_count; ++i) { values[count++] = state->enemies[i].hp; total += state->enemies[i].hp;
  if (srch_fragile(&state->enemies[i])) ++fragile; }
 int minimum = count ? values[0] : 0, maximum = count ? values[0] : 0, median = srch_median(values, count);
 for (int i = 1; i < count; ++i) { if (values[i] < minimum) minimum = values[i]; if (values[i] > maximum) maximum = values[i]; }
 const Enemy *leader = top >= 0 ? &state->enemies[top] : NULL;
 snprintf(out, LINE_LEN, "STATS enemies=%d avg_hp=%d median_hp=%d min_hp=%d max_hp=%d pressure=%d fragile=%d accuracy_bp=%d top=%s top_speed=%d",
  count, count ? total / count : 0, median, minimum, maximum, pressure, fragile, accuracy(state), leader ? leader->ident : "-", leader ? leader->speed : 0);
}

void met_lanes(const State *state, Result *result) {
 LaneRow rows[8]; reg_lanes(state, rows); result->ok = true; result->count = 0;
 for (int i = 0; i < 8; ++i) snprintf(result->lines[result->count++], LINE_LEN, "LANE lane=%d enemies=%d nearest=%d pressure=%d",
  rows[i].lane, rows[i].count, rows[i].nearest, rows[i].pressure);
}
