#include "app.h"

static int cmp_numbers(const void *left, const void *right) {
  ll a = *(const ll *)left;
  ll b = *(const ll *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

static int cmp_bodies(const void *left, const void *right) {
  const Body *a = *(const Body *const *)left;
  const Body *b = *(const Body *const *)right;
  return strcmp(a->bid, b->bid);
}

ll median_of_sorted(const ll *values, int count) {
  if (count == 0) {
    return 0;
  }
  int mid = count / 2;
  if (count % 2 == 1) {
    return values[mid];
  }
  return (values[mid - 1] + values[mid]) / 2;
}

ll mean_of(const ll *values, int count) {
  if (count == 0) {
    return 0;
  }
  ll total = 0;
  for (int i = 0; i < count; i += 1) {
    total += values[i];
  }
  return total / count;
}

void aggregate_line(const ll *values, int count, char *out, size_t cap) {
  if (count == 0) {
    snprintf(out, cap, "AGG count=0 sum=0 min=0 max=0 mean=0 median=0");
    return;
  }
  ll ordered[MAX_BODIES];
  ll total = 0;
  for (int i = 0; i < count; i += 1) {
    ordered[i] = values[i];
    total += values[i];
  }
  qsort(ordered, (size_t)count, sizeof(ll), cmp_numbers);
  snprintf(out, cap, "AGG count=%d sum=%lld min=%lld max=%lld mean=%lld median=%lld",
           count, total, ordered[0], ordered[count - 1],
           total / count, median_of_sorted(ordered, count));
}

void cmd_stats(Store *store, Reply *reply) {
  static const char *sorted_kinds[KIND_COUNT] = {
    "ASTEROID", "COMET", "DWARF", "MOON", "PLANET"
  };
  for (int k = 0; k < KIND_COUNT; k += 1) {
    int tally = 0;
    for (int i = 0; i < store->count; i += 1) {
      if (strcmp(store->items[i].kind, sorted_kinds[k]) == 0) {
        tally += 1;
      }
    }
    if (tally > 0) {
      char line[64];
      snprintf(line, sizeof(line), "KIND %s %d", sorted_kinds[k], tally);
      reply_add(reply, line);
    }
  }
  Body *bodies[MAX_BODIES];
  ll distances[MAX_BODIES];
  for (int i = 0; i < store->count; i += 1) {
    bodies[i] = &store->items[i];
    distances[i] = store->items[i].distance;
  }
  qsort(bodies, (size_t)store->count, sizeof(Body *), cmp_bodies);
  qsort(distances, (size_t)store->count, sizeof(ll), cmp_numbers);
  ll total_radius = 0;
  int deepest = -1;
  const char *deepest_id = "-";
  for (int i = 0; i < store->count; i += 1) {
    total_radius += bodies[i]->radius;
    int depth = store_depth(store, bodies[i]->bid);
    if (depth > deepest) {
      deepest = depth;
      deepest_id = bodies[i]->bid;
    }
  }
  char line[160];
  snprintf(line, sizeof(line), "TOTAL bodies=%d radius=%lld distance_mean=%lld distance_median=%lld deepest=%s",
           store->count, total_radius, mean_of(distances, store->count),
           median_of_sorted(distances, store->count), deepest_id);
  reply_add(reply, line);
}
