#include "common.h"

static int cmp_i64(const void *left, const void *right) {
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

int64_t met_mean(const int64_t *values, int count) {
  int64_t total = 0;
  for (int i = 0; i < count; i++) {
    total += values[i];
  }
  if (count <= 0) {
    return 0;
  }
  return total / count;
}

int64_t met_median(const int64_t *values, int count) {
  int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
  if (ordered == NULL || count <= 0) {
    free(ordered);
    return 0;
  }
  memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
  qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
  int middle = count / 2;
  int64_t result;
  if (count % 2 == 1) {
    result = ordered[middle];
  } else {
    result = (ordered[middle - 1] + ordered[middle]) / 2;
  }
  free(ordered);
  return result;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
  if (count <= 0) {
    return 0;
  }
  int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
  if (ordered == NULL) {
    return 0;
  }
  memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
  qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
  int64_t size = (int64_t)count;
  int64_t rank = ((int64_t)percent * size + 99) / 100;
  if (rank < 1) {
    rank = 1;
  }
  if (rank > size) {
    rank = size;
  }
  int64_t result = ordered[rank - 1];
  free(ordered);
  return result;
}

bool met_summarize(const Registry *reg, MetStats *out) {
  if (reg->result_count == 0) {
    return false;
  }
  int count = reg->result_count;
  int64_t *times = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
  if (times == NULL) {
    return false;
  }
  for (int i = 0; i < count; i++) {
    times[i] = reg->results[i].time;
  }
  int64_t avg = met_mean(times, count);
  int64_t p90 = met_percentile(times, count, 90);
  int64_t p10 = met_percentile(times, count, 10);
  int64_t flagged = 0;
  for (int i = 0; i < count; i++) {
    if (times[i] * 100 > avg * 150) {
      flagged++;
    }
  }
  out->results = count;
  out->mean = avg;
  out->median = met_median(times, count);
  out->p90 = p90;
  out->spread = p90 - p10;
  out->outliers = flagged;
  free(times);
  return true;
}

void met_render_stats(const MetStats *stats, int rig_count, char *out, size_t cap) {
  snprintf(out, cap,
           "STATS rigs=%d results=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " p90=%" PRId64 " spread=%" PRId64
           " outliers=%" PRId64,
           rig_count, stats->results, stats->mean, stats->median, stats->p90,
           stats->spread, stats->outliers);
}
