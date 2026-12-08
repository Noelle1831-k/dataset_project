#include "common.h"

static int compare_scores(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

static int64_t mean_of(const int64_t *values, int count) {
  int64_t total = 0;
  if (count == 0) {
    return 0;
  }
  for (int i = 0; i < count; ++i) {
    total += values[i];
  }
  return total / count;
}

static int64_t median_of(const int64_t *values, int count) {
  if (count == 0) {
    return 0;
  }
  if (count % 2 == 1) {
    return values[count / 2];
  }
  return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t percentile_of(const int64_t *values, int count, int64_t permille) {
  int64_t index;
  if (count == 0) {
    return 0;
  }
  index = ((int64_t)(count - 1) * permille) / 1000;
  return values[index];
}

static int count_outliers(const int64_t *values, int count, int64_t mean) {
  int outliers = 0;
  for (int i = 0; i < count; ++i) {
    if (values[i] > mean + 25) {
      outliers += 1;
    }
  }
  return outliers;
}

void met_report(const Entity *const *rows, int count, const char *scope,
                char *out, size_t cap) {
  int64_t values[REG_MAX_ENTITIES];
  int64_t total_bytes = 0;
  int64_t mean;
  int64_t median;
  int64_t p90;
  int outliers;
  for (int i = 0; i < count; ++i) {
    values[i] = dom_score(rows[i]);
    total_bytes += rows[i]->nbytes;
  }
  if (count > 1) {
    qsort(values, (size_t)count, sizeof(values[0]), compare_scores);
  }
  mean = mean_of(values, count);
  median = median_of(values, count);
  p90 = percentile_of(values, count, 900);
  outliers = count_outliers(values, count, mean);
  snprintf(out, cap,
           "OK REPORT scope=%s count=%d mean=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " outliers=%d bytes=%" PRId64,
           scope, count, mean, median, p90, outliers, total_bytes);
}
