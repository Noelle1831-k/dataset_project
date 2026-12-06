#include "app.h"

typedef struct {
  int reach;
  int landmark;
  int degree;
  int pid;
} RankRow;

static int rank_compare(const void *a, const void *b) {
  const RankRow *left = (const RankRow *)a;
  const RankRow *right = (const RankRow *)b;
  if (left->reach != right->reach) {
    return (left->reach > right->reach) ? -1 : 1;
  }
  if (left->landmark != right->landmark) {
    return (left->landmark > right->landmark) ? -1 : 1;
  }
  if (left->degree != right->degree) {
    return (left->degree > right->degree) ? -1 : 1;
  }
  if (left->pid != right->pid) {
    return (left->pid < right->pid) ? -1 : 1;
  }
  return 0;
}

void format_rank(Store *store, int limit, char *out) {
  if (store->nplaces == 0) {
    strcpy(out, "RANK 0");
    return;
  }
  int ids[MAX_PLACES];
  long long dist[MAX_PLACES];
  int hops[MAX_PLACES];
  int prev[MAX_PLACES];
  RankRow rows[MAX_PLACES];
  int count = collect_ids(store, ids);
  int i = 0;
  for (i = 0; i < count; i += 1) {
    int pid = ids[i];
    shortest_paths(store, pid, ids, count, dist, hops, prev);
    int reach = 0;
    int j = 0;
    for (j = 0; j < count; j += 1) {
      if (j != i && dist[j] < INF_DIST) {
        reach += 1;
      }
    }
    int slot = store_find_place(store, pid);
    rows[i].reach = reach;
    rows[i].landmark = (slot >= 0) ? store->places[slot].landmark : 0;
    rows[i].degree = store_degree(store, pid);
    rows[i].pid = pid;
  }
  qsort(rows, (size_t)count, sizeof(RankRow), rank_compare);
  if (count > limit) {
    count = limit;
  }
  int used = snprintf(out, OUT_MAX, "RANK %d", count);
  for (i = 0; i < count; i += 1) {
    used += snprintf(out + used, (size_t)(OUT_MAX - used), " %d:%d", rows[i].pid, rows[i].reach);
  }
}
