#include "app.h"

int longest_path(const Store *store) {
  int ids[MAX_NODES];
  int count = store_all_ids(store, ids);
  if (count == 0) {
    return 0;
  }
  int bound = count;
  int best[MAX_NODES];
  for (int index = 0; index < count; index += 1) {
    best[index] = 1;
  }
  int rounds = 0;
  while (rounds < bound) {
    bool changed = false;
    for (int index = 0; index < store->edge_count; index += 1) {
      int src_slot = store_find(store, store->edges[index].src);
      int dst_slot = store_find(store, store->edges[index].dst);
      if (src_slot < 0 || dst_slot < 0) {
        continue;
      }
      int candidate = best[dst_slot] + 1;
      if (candidate <= bound && best[src_slot] < candidate) {
        best[src_slot] = candidate;
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
    rounds += 1;
  }
  int maximum = 0;
  for (int index = 0; index < count; index += 1) {
    if (best[index] > maximum) {
      maximum = best[index];
    }
  }
  return maximum;
}

int orphan_count(const Store *store) {
  int out_degree[MAX_NODES];
  int in_degree[MAX_NODES];
  for (int index = 0; index < store->node_count; index += 1) {
    out_degree[index] = 0;
    in_degree[index] = 0;
  }
  for (int index = 0; index < store->edge_count; index += 1) {
    int src_slot = store_find(store, store->edges[index].src);
    int dst_slot = store_find(store, store->edges[index].dst);
    if (src_slot >= 0) {
      out_degree[src_slot] += 1;
    }
    if (dst_slot >= 0) {
      in_degree[dst_slot] += 1;
    }
  }
  int total = 0;
  for (int index = 0; index < store->node_count; index += 1) {
    if (out_degree[index] == 0 && in_degree[index] == 0) {
      total += 1;
    }
  }
  return total;
}

int average_fanout_bp(const Store *store) {
  if (store->node_count == 0) {
    return 0;
  }
  return (store->edge_count * 10000) / store->node_count;
}

void stats_line(const Store *store, char *out, size_t capacity) {
  snprintf(out, capacity,
           "OK STATS nodes=%d edges=%d orphans=%d maxdepth=%d avgfan_bp=%d cyclic=%d",
           store->node_count, store->edge_count, orphan_count(store),
           longest_path(store), average_fanout_bp(store), nodes_on_cycle(store));
}

void impact_line(int nid, const int *dependents, int count, char *out, size_t capacity) {
  size_t used = (size_t)snprintf(out, capacity, "OK IMPACT %d %d", nid, count);
  for (int index = 0; index < count && used < capacity; index += 1) {
    used += (size_t)snprintf(out + used, capacity - used, " %d", dependents[index]);
  }
}

void cycle_line(int count, const int *cycle, char *out, size_t capacity) {
  if (count == 0) {
    snprintf(out, capacity, "OK CYCLE NONE");
    return;
  }
  size_t used = (size_t)snprintf(out, capacity, "OK CYCLE %d", count);
  for (int index = 0; index < count && used < capacity; index += 1) {
    used += (size_t)snprintf(out + used, capacity - used, " %d", cycle[index]);
  }
}

void rank_line(int k, const ScorePair *pairs, int count, char *out, size_t capacity) {
  size_t used = (size_t)snprintf(out, capacity, "OK RANK %d %d", k, count);
  for (int index = 0; index < count && used < capacity; index += 1) {
    used += (size_t)snprintf(out + used, capacity - used, " %d:%d",
                             pairs[index].id, pairs[index].score);
  }
}
