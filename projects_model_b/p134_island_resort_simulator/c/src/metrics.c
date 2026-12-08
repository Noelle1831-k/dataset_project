#include "common.h"

static int compare_values(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  return (a > b) - (a < b);
}

int64_t met_mean(const int64_t *values, int n) {
  if (n == 0) return 0;
  int64_t total = 0;
  for (int i = 0; i < n; ++i) total += values[i];
  return total / (int64_t)n;
}

int64_t met_median(const int64_t *values, int n) {
  if (n == 0) return 0;
  int64_t copy[MAX_FACILITIES];
  memcpy(copy, values, (size_t)n * sizeof(int64_t));
  qsort(copy, (size_t)n, sizeof(int64_t), compare_values);
  int middle = n / 2;
  if (n % 2) return copy[middle];
  return (copy[middle - 1] + copy[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int n, int percent) {
  if (n == 0) return 0;
  int64_t copy[MAX_FACILITIES];
  memcpy(copy, values, (size_t)n * sizeof(int64_t));
  qsort(copy, (size_t)n, sizeof(int64_t), compare_values);
  return copy[(int64_t)(n - 1) * percent / 100];
}

int64_t met_outliers(const int64_t *values, int n) {
  int64_t center = met_mean(values, n), count = 0;
  for (int i = 0; i < n; ++i) {
    int64_t delta = values[i] > center ? values[i] - center : center - values[i];
    if (delta > 250) count += 1;
  }
  return count;
}

void met_format(const Registry *registry, char *out, size_t cap) {
  int64_t appeals[MAX_FACILITIES];
  int64_t cost = 0, capacity = 0, low = 0, high = 0;
  const Facility *best = NULL;
  for (int i = 0; i < registry->n; ++i) {
    const Facility *item = &registry->items[i];
    appeals[i] = item->appeal;
    cost += item->cost;
    capacity += item->capacity;
    if (i == 0 || item->appeal < low) low = item->appeal;
    if (i == 0 || item->appeal > high) high = item->appeal;
    if (best == NULL || item->appeal > best->appeal ||
        (item->appeal == best->appeal && strcmp(item->id, best->id) < 0)) best = item;
  }
  const char *top_id = best == NULL ? "-" : best->id;
  snprintf(out, cap, "STATS count=%d capacity=%" PRId64 " appeal_mean=%" PRId64 " appeal_median=%" PRId64 " appeal_p90=%" PRId64 " appeal_min=%" PRId64 " appeal_max=%" PRId64 " outliers=%" PRId64 " cost_total=%" PRId64 " top_id=%s",
           registry->n, capacity, met_mean(appeals, registry->n), met_median(appeals, registry->n),
           met_percentile(appeals, registry->n, 90), low, high, met_outliers(appeals, registry->n), cost, top_id);
}
