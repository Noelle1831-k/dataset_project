#include "common.h"

bool srch_fragile(const Enemy *enemy) { return enemy->hp <= 10; }

static int int_order(const void *left, const void *right) {
 int a = *(const int *)left, b = *(const int *)right; return a < b ? -1 : a > b ? 1 : 0;
}

int srch_median(int *values, int count) {
 if (count == 0) return 0; qsort(values, (size_t)count, sizeof(int), int_order);
 if (count % 2) return values[count / 2]; return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int srch_top_threat(const State *state) {
 int best = -1;
 for (int i = 0; i < state->enemy_count; ++i) {
  if (best < 0 || state->enemies[i].speed > state->enemies[best].speed ||
   (state->enemies[i].speed == state->enemies[best].speed && strcmp(state->enemies[i].ident, state->enemies[best].ident) < 0)) best = i;
 }
 return best;
}

int srch_pressure(const State *state) {
 int total = 0;
 for (int i = 0; i < state->enemy_count; ++i) total += state->enemies[i].speed;
 return total;
}
