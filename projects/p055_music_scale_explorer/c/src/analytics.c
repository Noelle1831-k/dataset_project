#include "app.h"

static long long sum_notes(const Store *store) {
  long long total = 0;
  int i = 0;
  while (i < store->count) {
    int j = 0;
    while (j < store->slots[i].deg_count) {
      total += store->slots[i].degrees[j];
      j += 1;
    }
    i += 1;
  }
  return total;
}

static void span_bounds(const Store *store, int *max_out, int *min_out) {
  if (store->count == 0) {
    *max_out = 0;
    *min_out = 0;
    return;
  }
  int max_span = scale_span(&store->slots[0]);
  int min_span = max_span;
  int i = 1;
  while (i < store->count) {
    int width = scale_span(&store->slots[i]);
    if (width > max_span) {
      max_span = width;
    }
    if (width < min_span) {
      min_span = width;
    }
    i += 1;
  }
  *max_out = max_span;
  *min_out = min_span;
}

void print_stats(const Store *store) {
  long long plays = 0;
  long long deg_sum = 0;
  long long span_sum = 0;
  int i = 0;
  while (i < store->count) {
    const Scale *scale = &store->slots[i];
    plays += scale->plays;
    deg_sum += scale->deg_count;
    span_sum += scale_span(scale);
    i += 1;
  }
  int count = store->count;
  int avg_deg = 0;
  int avg_span = 0;
  if (count > 0) {
    avg_deg = (int)(deg_sum / count);
    avg_span = (int)(span_sum / count);
  }
  int max_span = 0;
  int min_span = 0;
  span_bounds(store, &max_span, &min_span);
  printf("STATS count=%d plays=%lld avgdeg=%d avgspan=%d maxspan=%d minspan=%d sumnotes=%lld\n",
         count, plays, avg_deg, avg_span, max_span, min_span, sum_notes(store));
}
