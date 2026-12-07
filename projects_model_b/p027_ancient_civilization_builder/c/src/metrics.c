#include "common.h"

static int met_compare(const void *left_ptr, const void *right_ptr) {
  int64_t left = *(const int64_t *)left_ptr;
  int64_t right = *(const int64_t *)right_ptr;
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

void met_rollup(const int64_t *values, int n, Metrics *out) {
  memset(out, 0, sizeof(*out));
  out->count = n;
  if (n <= 0) {
    return;
  }
  int64_t ordered[MAX_STRUCTURES];
  int count = n;
  if (count > MAX_STRUCTURES) {
    count = MAX_STRUCTURES;
  }
  for (int i = 0; i < count; i++) {
    ordered[i] = values[i];
    out->sum += values[i];
  }
  qsort(ordered, (size_t)count, sizeof(int64_t), met_compare);
  out->mean = out->sum / count;
  int mid = count / 2;
  if (count % 2 == 1) {
    out->median = ordered[mid];
  } else {
    out->median = (ordered[mid - 1] + ordered[mid]) / 2;
  }
  out->min = ordered[0];
  out->max = ordered[count - 1];
  int64_t rank = (95LL * count + 99) / 100 - 1;
  if (rank < 0) {
    rank = 0;
  }
  if (rank > count - 1) {
    rank = count - 1;
  }
  out->p95 = ordered[rank];
}

StatusCode met_report(const State *state, const Registry *reg, char (*lines)[MAX_LINE],
                      int *nlines) {
  int64_t values[MAX_STRUCTURES];
  int count = reg->count;
  int64_t level_sum = 0;
  int64_t value_sum = 0;
  for (int i = 0; i < count; i++) {
    values[i] = dom_output_total(&reg->items[i], state->era);
    level_sum += reg->items[i].level;
    value_sum += dom_structure_value(&reg->items[i]);
  }
  Metrics stats;
  met_rollup(values, count, &stats);
  snprintf(lines[0], MAX_LINE,
           "REPORT turn=%" PRId64 " era=%s structures=%d population=%" PRId64
           " happiness=%" PRId64 " score=%" PRId64 " food=%" PRId64 " wood=%" PRId64
           " stone=%" PRId64 " gold=%" PRId64,
           state->turn, dom_era_name(state->era), count, dom_population(reg), state->happiness,
           dom_civ_score(reg, state), state->res.food, state->res.wood, state->res.stone,
           state->res.gold);
  snprintf(lines[1], MAX_LINE,
           "METRIC count=%d output_sum=%" PRId64 " output_mean=%" PRId64
           " output_median=%" PRId64 " output_min=%" PRId64 " output_max=%" PRId64
           " output_p95=%" PRId64 " level_sum=%" PRId64 " value_sum=%" PRId64,
           stats.count, stats.sum, stats.mean, stats.median, stats.min, stats.max, stats.p95,
           level_sum, value_sum);
  *nlines = 2;
  return ST_OK;
}
