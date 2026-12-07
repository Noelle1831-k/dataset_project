#include "common.h"

static int64_t floor_div(int64_t numerator, int64_t denominator) {
  if (numerator >= 0) return numerator / denominator;
  return -((-numerator + denominator - 1) / denominator);
}

static int compare_i64(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  return a < b ? -1 : a > b ? 1 : 0;
}

int64_t met_average(const int64_t *values, int count) {
  if (count == 0) return 0;
  int64_t total = 0;
  for (int i = 0; i < count; ++i) total += values[i];
  return floor_div(total, count);
}

int64_t met_median(const int64_t *values, int count) {
  if (count == 0) return 0;
  int64_t ordered[MAX_MATCHES];
  memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
  qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
  int middle = count / 2;
  if (count % 2 == 1) return ordered[middle];
  return floor_div(ordered[middle - 1] + ordered[middle], 2);
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
  if (count == 0) return 0;
  int64_t ordered[MAX_MATCHES];
  memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
  qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
  int index = (count - 1) * percent / 100;
  return ordered[index];
}

int64_t met_outlier_count(const int64_t *values, int count) {
  if (count < 3) return 0;
  int64_t mean = met_average(values, count);
  int64_t outliers = 0;
  for (int i = 0; i < count; ++i) {
    if (llabs(values[i] - mean) > 250) outliers += 1;
  }
  return outliers;
}

void met_summarize(const Registry *registry, Summary *out) {
  int64_t home_probs[MAX_MATCHES];
  int64_t edge_values[MAX_MATCHES];
  int count = reg_count(registry);
  for (int i = 0; i < count; ++i) {
    int64_t probs[3];
    dom_probabilities(&registry->items[i], probs);
    home_probs[i] = probs[0];
    edge_values[i] = srch_top_edge(&registry->items[i]);
  }
  out->matches = count;
  out->open = reg_status_count(registry, "OPEN");
  out->voided = reg_status_count(registry, "VOID");
  out->settled = reg_status_count(registry, "SETTLED");
  out->avg_home = met_average(home_probs, count);
  out->median_edge = met_median(edge_values, count);
  out->p90_edge = met_percentile(edge_values, count, 90);
  out->outliers = met_outlier_count(edge_values, count);
  strcpy(out->top, "-");
  if (count > 0) {
    int best = 0;
    for (int i = 1; i < count; ++i) {
      int64_t edge = edge_values[i];
      int64_t best_edge = edge_values[best];
      if (edge > best_edge || (edge == best_edge &&
          strcmp(registry->items[i].id, registry->items[best].id) < 0)) {
        best = i;
      }
    }
    strcpy(out->top, registry->items[best].id);
  }
}

void met_render_report(const Summary *summary, char *out, size_t cap) {
  snprintf(out, cap, "OK REPORT matches=%" PRId64 " open=%" PRId64 " void=%" PRId64
           " settled=%" PRId64 " avg_home=%" PRId64 " median_edge=%" PRId64
           " p90_edge=%" PRId64 " outliers=%" PRId64 " top=%s",
           summary->matches, summary->open, summary->voided, summary->settled,
           summary->avg_home, summary->median_edge, summary->p90_edge,
           summary->outliers, summary->top);
}

void met_render_filter_row(const Match *match, int64_t probability, int64_t edge,
                           char *out, size_t cap) {
  snprintf(out, cap, "ROW id=%s league=%s status=%s prob=%" PRId64 " edge=%" PRId64,
           match->id, match->league, match->status, probability, edge);
}
