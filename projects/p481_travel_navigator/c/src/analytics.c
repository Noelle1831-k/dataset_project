#include "app.h"

static int find_root(int *parent, int node) {
  int root = node;
  while (parent[root] != root) {
    root = parent[root];
  }
  int cur = node;
  while (parent[cur] != root) {
    int next = parent[cur];
    parent[cur] = root;
    cur = next;
  }
  return root;
}

int component_count(Store *store) {
  int ids[MAX_PLACES];
  int parent[MAX_PLACES];
  int count = collect_ids(store, ids);
  int i = 0;
  for (i = 0; i < count; i += 1) {
    parent[i] = i;
  }
  int r = 0;
  for (r = 0; r < MAX_ROUTES; r += 1) {
    if (!store->routes[r].used) {
      continue;
    }
    int left = find_pos(ids, count, store->routes[r].src);
    int right = find_pos(ids, count, store->routes[r].dst);
    if (left < 0 || right < 0) {
      continue;
    }
    int left_root = find_root(parent, left);
    int right_root = find_root(parent, right);
    if (left_root == right_root) {
      continue;
    }
    if (left_root < right_root) {
      parent[right_root] = left_root;
    } else {
      parent[left_root] = right_root;
    }
  }
  int roots = 0;
  for (i = 0; i < count; i += 1) {
    if (find_root(parent, i) == i) {
      roots += 1;
    }
  }
  return roots;
}

int mean_minutes(Store *store) {
  long long total = 0;
  int count = 0;
  int r = 0;
  for (r = 0; r < MAX_ROUTES; r += 1) {
    if (store->routes[r].used) {
      total += store->routes[r].minutes;
      count += 1;
    }
  }
  if (count == 0) {
    return 0;
  }
  return (int)(total / count);
}

void format_stats(Store *store, char *out) {
  snprintf(out, OUT_MAX, "STATS places=%d routes=%d landmarks=%d contacts=%d components=%d avgmin=%d",
           store->nplaces, store->nroutes, store_landmark_count(store), store_contact_count(store),
           component_count(store), mean_minutes(store));
}
