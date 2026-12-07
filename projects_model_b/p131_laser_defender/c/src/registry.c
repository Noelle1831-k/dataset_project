#include "common.h"

int reg_find(const State *state, const char *ident) {
 for (int i = 0; i < state->enemy_count; ++i) if (strcmp(state->enemies[i].ident, ident) == 0) return i;
 return -1;
}

StatusCode reg_add(State *state, const Enemy *enemy, char *error) {
 if (reg_find(state, enemy->ident) >= 0) { snprintf(error, LINE_LEN, "ERR EXISTS id=%s", enemy->ident); return ST_EXISTS; }
 if (state->enemy_count >= MAX_ENEMIES) { snprintf(error, LINE_LEN, "ERR LIMIT arena full"); return ST_LIMIT; }
 state->enemies[state->enemy_count++] = *enemy; ++state->total_spawned; return ST_OK;
}

bool reg_remove(State *state, const char *ident, Enemy *removed) {
 int index = reg_find(state, ident); if (index < 0) return false; *removed = state->enemies[index];
 for (int i = index; i + 1 < state->enemy_count; ++i) state->enemies[i] = state->enemies[i + 1];
 --state->enemy_count; ++state->total_removed; return true;
}

static int enemy_order(const void *left, const void *right) {
 const Enemy *a = (const Enemy *)left; const Enemy *b = (const Enemy *)right;
 if (a->distance != b->distance) return a->distance < b->distance ? -1 : 1;
 return strcmp(a->ident, b->ident);
}

void reg_ordered(const State *state, Enemy *rows, int *count) {
 *count = state->enemy_count; for (int i = 0; i < *count; ++i) rows[i] = state->enemies[i];
 qsort(rows, (size_t)*count, sizeof(Enemy), enemy_order);
}

void reg_lanes(const State *state, LaneRow *rows) {
 for (int lane = 0; lane < 8; ++lane) { rows[lane].lane = lane; rows[lane].count = 0; rows[lane].nearest = -1; rows[lane].pressure = 0; }
 for (int i = 0; i < state->enemy_count; ++i) {
  LaneRow *row = &rows[state->enemies[i].lane]; ++row->count; row->pressure += state->enemies[i].speed;
  if (row->nearest < 0 || state->enemies[i].distance < row->nearest) row->nearest = state->enemies[i].distance;
 }
}
