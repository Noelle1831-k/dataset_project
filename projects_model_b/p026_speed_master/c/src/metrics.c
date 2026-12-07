#include "common.h"

static int compare_i64(const void *left_raw, const void *right_raw) {
  int64_t left = *(const int64_t *)left_raw;
  int64_t right = *(const int64_t *)right_raw;
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

static int percentile_index(int size, int percentage) {
  int index = (size * percentage) / 100;
  if (index > size - 1) {
    return size - 1;
  }
  return index;
}

void met_summarise(const int64_t *times, int count, Stats *out) {
  int64_t total = 0;
  int index;
  int64_t *ordered;
  out->count = 0;
  out->avg = 0;
  out->median = 0;
  out->p90 = 0;
  out->best = 0;
  if (count <= 0) {
    return;
  }
  ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
  if (ordered == NULL) {
    return;
  }
  memcpy(ordered, times, sizeof(int64_t) * (size_t)count);
  qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
  for (index = 0; index < count; index += 1) {
    total += ordered[index];
  }
  out->count = (int64_t)count;
  out->avg = total / (int64_t)count;
  out->median = ordered[(count - 1) / 2];
  out->p90 = ordered[percentile_index(count, 90)];
  out->best = ordered[0];
  free(ordered);
}

StatusCode met_format_report(const Registry *reg, LineBuf *out) {
  int64_t *times;
  int index;
  Counts counts;
  Stats stats;
  char line[192];
  if (reg->lap_count <= 0) {
    return ST_EMPTY;
  }
  times = (int64_t *)malloc(sizeof(int64_t) * (size_t)reg->lap_count);
  if (times == NULL) {
    return ST_STATE;
  }
  for (index = 0; index < reg->lap_count; index += 1) {
    times[index] = reg->laps[index].time;
  }
  met_summarise(times, reg->lap_count, &stats);
  free(times);
  reg_counts(reg, &counts);
  snprintf(line, sizeof(line),
           "REPORT cars=%" PRId64 " tracks=%" PRId64 " laps=%" PRId64 " clean=%" PRId64
           " avg=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " best=%" PRId64,
           counts.cars, counts.tracks, counts.laps, counts.clean, stats.avg, stats.median,
           stats.p90, stats.best);
  lb_push(out, line);
  return ST_OK;
}

void met_format_form(char *buffer, size_t cap, const char *car_id, int64_t score,
                     const char *tier, int64_t laps) {
  snprintf(buffer, cap, "FORM car=%s score=%" PRId64 " tier=%s laps=%" PRId64, car_id, score,
           tier, laps);
}
