#include "app.h"

static HeapNode g_heap[MAX_ROUTES * 2 + MAX_PLACES];

static int heap_less(const HeapNode *left, const HeapNode *right) {
  if (left->dist != right->dist) {
    return left->dist < right->dist;
  }
  if (left->hops != right->hops) {
    return left->hops < right->hops;
  }
  return left->node < right->node;
}

static void heap_push(int *size, HeapNode node) {
  int index = *size;
  g_heap[index] = node;
  *size += 1;
  while (index > 0) {
    int parent = (index - 1) / 2;
    if (!heap_less(&g_heap[index], &g_heap[parent])) {
      break;
    }
    HeapNode swap = g_heap[index];
    g_heap[index] = g_heap[parent];
    g_heap[parent] = swap;
    index = parent;
  }
}

static HeapNode heap_pop(int *size) {
  HeapNode top = g_heap[0];
  *size -= 1;
  if (*size > 0) {
    g_heap[0] = g_heap[*size];
    int index = 0;
    while (1) {
      int left = index * 2 + 1;
      int right = index * 2 + 2;
      int best = index;
      if (left < *size && heap_less(&g_heap[left], &g_heap[best])) {
        best = left;
      }
      if (right < *size && heap_less(&g_heap[right], &g_heap[best])) {
        best = right;
      }
      if (best == index) {
        break;
      }
      HeapNode swap = g_heap[index];
      g_heap[index] = g_heap[best];
      g_heap[best] = swap;
      index = best;
    }
  }
  return top;
}

int collect_ids(Store *store, int *ids) {
  int count = 0;
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (store->places[i].used) {
      ids[count] = store->places[i].pid;
      count += 1;
    }
  }
  return count;
}

int find_pos(const int *ids, int count, int pid) {
  int i = 0;
  for (i = 0; i < count; i += 1) {
    if (ids[i] == pid) {
      return i;
    }
  }
  return -1;
}

void shortest_paths(Store *store, int start, const int *ids, int count,
                    long long *dist, int *hops, int *prev) {
  int i = 0;
  for (i = 0; i < count; i += 1) {
    dist[i] = INF_DIST;
    hops[i] = 1 << 30;
    prev[i] = -1;
  }
  int start_pos = find_pos(ids, count, start);
  if (start_pos < 0) {
    return;
  }
  dist[start_pos] = 0;
  hops[start_pos] = 0;
  int heap_size = 0;
  HeapNode root;
  root.dist = 0;
  root.hops = 0;
  root.node = start_pos;
  heap_push(&heap_size, root);
  while (heap_size > 0) {
    HeapNode cur = heap_pop(&heap_size);
    if (cur.dist > dist[cur.node] || (cur.dist == dist[cur.node] && cur.hops > hops[cur.node])) {
      continue;
    }
    int r = 0;
    for (r = 0; r < MAX_ROUTES; r += 1) {
      Route *route = &store->routes[r];
      if (!route->used) {
        continue;
      }
      int other = -1;
      if (route->src == ids[cur.node]) {
        other = route->dst;
      } else if (route->dst == ids[cur.node]) {
        other = route->src;
      } else {
        continue;
      }
      int other_pos = find_pos(ids, count, other);
      if (other_pos < 0) {
        continue;
      }
      long long nd = cur.dist + route->minutes;
      int nh = cur.hops + 1;
      if (nd < dist[other_pos] || (nd == dist[other_pos] && nh < hops[other_pos])) {
        dist[other_pos] = nd;
        hops[other_pos] = nh;
        prev[other_pos] = cur.node;
        HeapNode next_node;
        next_node.dist = nd;
        next_node.hops = nh;
        next_node.node = other_pos;
        heap_push(&heap_size, next_node);
      } else if (nd == dist[other_pos] && nh == hops[other_pos]) {
        int prev_id = (prev[other_pos] >= 0) ? ids[prev[other_pos]] : MAX_ID + 1;
        if (ids[cur.node] < prev_id) {
          prev[other_pos] = cur.node;
        }
      }
    }
  }
}

void format_route(Store *store, int src, int dst, char *out) {
  if (src == dst) {
    snprintf(out, OUT_MAX, "ROUTE 0 0 %d", src);
    return;
  }
  int ids[MAX_PLACES];
  long long dist[MAX_PLACES];
  int hops[MAX_PLACES];
  int prev[MAX_PLACES];
  int path[MAX_PLACES];
  int count = collect_ids(store, ids);
  shortest_paths(store, src, ids, count, dist, hops, prev);
  int src_pos = find_pos(ids, count, src);
  int dst_pos = find_pos(ids, count, dst);
  if (src_pos < 0 || dst_pos < 0 || dist[dst_pos] >= INF_DIST) {
    strcpy(out, "ERR NO_PATH");
    return;
  }
  int path_count = 0;
  int node = dst_pos;
  int guard = 0;
  while (node >= 0 && guard <= count + 1) {
    path[path_count] = ids[node];
    path_count += 1;
    if (node == src_pos) {
      break;
    }
    node = prev[node];
    guard += 1;
  }
  if (path_count == 0 || path[path_count - 1] != src) {
    strcpy(out, "ERR NO_PATH");
    return;
  }
  int used = snprintf(out, OUT_MAX, "ROUTE %lld %d", dist[dst_pos], hops[dst_pos]);
  int i = 0;
  for (i = path_count - 1; i >= 0; i -= 1) {
    used += snprintf(out + used, (size_t)(OUT_MAX - used), " %d", path[i]);
  }
}

static int pair_compare(const void *a, const void *b) {
  const NearPair *left = (const NearPair *)a;
  const NearPair *right = (const NearPair *)b;
  if (left->dist != right->dist) {
    return (left->dist < right->dist) ? -1 : 1;
  }
  if (left->pid != right->pid) {
    return (left->pid < right->pid) ? -1 : 1;
  }
  return 0;
}

void format_nearby(Store *store, int pid, int k, char *out) {
  int ids[MAX_PLACES];
  long long dist[MAX_PLACES];
  int hops[MAX_PLACES];
  int prev[MAX_PLACES];
  NearPair pairs[MAX_PLACES];
  int count = collect_ids(store, ids);
  shortest_paths(store, pid, ids, count, dist, hops, prev);
  int total = 0;
  int i = 0;
  for (i = 0; i < count; i += 1) {
    if (ids[i] == pid) {
      continue;
    }
    if (dist[i] < INF_DIST) {
      pairs[total].dist = dist[i];
      pairs[total].pid = ids[i];
      total += 1;
    }
  }
  qsort(pairs, (size_t)total, sizeof(NearPair), pair_compare);
  if (total > k) {
    total = k;
  }
  if (total == 0) {
    strcpy(out, "NEARBY 0");
    return;
  }
  int used = snprintf(out, OUT_MAX, "NEARBY %d", total);
  for (i = 0; i < total; i += 1) {
    used += snprintf(out + used, (size_t)(OUT_MAX - used), " %d:%lld", pairs[i].pid, pairs[i].dist);
  }
}
