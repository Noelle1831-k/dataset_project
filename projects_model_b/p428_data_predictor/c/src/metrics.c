#include "common.h"

int64_t met_predict_value(const Neighbor *neighbors, int count) {
  int64_t total = 0;
  for (int idx = 0; idx < count; idx += 1) {
    total += neighbors[idx].label;
  }
  return dom_round_half_away(total, count);
}

int64_t met_mae_bp(int64_t total_error, int samples) {
  if (samples <= 0) return 0;
  return dom_round_half_away(total_error * 10000, samples);
}

int64_t met_total_distance(const Neighbor *neighbors, int count) {
  int64_t total = 0;
  for (int idx = 0; idx < count; idx += 1) {
    total += neighbors[idx].dist;
  }
  return total;
}

void met_format_rank(char *buffer, size_t cap, int position, const DomDataset *dataset) {
  snprintf(buffer, cap, "RANK %d id=%s mae_bp=%" PRId64 " exact=%d samples=%d",
           position, dataset->ident, dataset->mae_bp, dataset->exact, dataset->nrows);
}

void met_format_summary(char *buffer, size_t cap, int datasets, int evaluated) {
  snprintf(buffer, cap, "REPORT datasets=%d evaluated=%d", datasets, evaluated);
}
