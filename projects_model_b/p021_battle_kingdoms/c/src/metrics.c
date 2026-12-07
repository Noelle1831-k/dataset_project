#include "common.h"

static int compare_i64(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(int64_t *values, int n) {
  if (n == 0) return 0;
  qsort(values, (size_t)n, sizeof(int64_t), compare_i64);
  int middle = n / 2;
  if (n % 2 == 1) return values[middle];
  return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(int64_t *values, int n, int percent) {
  if (n == 0) return 0;
  qsort(values, (size_t)n, sizeof(int64_t), compare_i64);
  int index = (n - 1) * percent / 100;
  return values[index];
}

int64_t met_max(int64_t *values, int n) {
  if (n == 0) return 0;
  int64_t highest = values[0];
  for (int index = 1; index < n; index++) {
    if (values[index] > highest) highest = values[index];
  }
  return highest;
}

int64_t met_spread(int64_t *values, int n) {
  if (n == 0) return 0;
  int64_t low = values[0], high = values[0];
  for (int index = 1; index < n; index++) {
    if (values[index] < low) low = values[index];
    if (values[index] > high) high = values[index];
  }
  return high - low;
}

void met_state(const Kingdom *k, char *out, size_t cap) {
  snprintf(out, cap,
           "STATE %s status=%s gold=%" PRId64 " wood=%" PRId64 " stone=%" PRId64
           " farms=%" PRId64 " mines=%" PRId64 " barracks=%" PRId64 " walls=%" PRId64
           " spear=%" PRId64 " archer=%" PRId64 " knight=%" PRId64 " troops=%" PRId64
           " power=%" PRId64 " raids_won=%" PRId64 " raids_lost=%" PRId64,
           k->name, k->status, k->gold, k->wood, k->stone, k->farms, k->mines,
           k->barracks, k->walls, k->spear, k->archer, k->knight, dom_troops(k),
           dom_power(k), k->raids_won, k->raids_lost);
}

int met_summary(const Registry *reg, const Journal *journal, char *out, size_t cap) {
  Totals totals = reg_tally(reg);
  Kingdom sorted[BK_MAX_KINGDOMS];
  int count = reg_sorted(reg, sorted);
  int64_t powers[BK_MAX_KINGDOMS];
  for (int index = 0; index < count; index++) powers[index] = dom_power(&sorted[index]);
  int64_t mean = totals.kingdoms == 0 ? 0 : totals.power / totals.kingdoms;
  int64_t highest = met_max(powers, count);
  int64_t width = met_spread(powers, count);
  snprintf(out, cap,
           "SUMMARY kingdoms=%" PRId64 " active=%" PRId64 " fallen=%" PRId64
           " gold=%" PRId64 " wood=%" PRId64 " stone=%" PRId64 " troops=%" PRId64
           " power=%" PRId64 " mean_power=%" PRId64 " median_power=%" PRId64
           " p90_power=%" PRId64 " max_power=%" PRId64 " spread=%" PRId64
           " journal=%d",
           totals.kingdoms, totals.active, totals.fallen, totals.gold, totals.wood,
           totals.stone, totals.troops, totals.power, mean, met_median(powers, count),
           met_percentile(powers, count, 90), highest, width, jrn_depth(journal));
  return ST_OK;
}
