#include "app.h"

static int compare_ints(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

void store_init(Store *store) {
  store->node_count = 0;
  store->edge_count = 0;
}

int store_find(const Store *store, int nid) {
  for (int index = 0; index < store->node_count; index += 1) {
    if (store->nodes[index].id == nid) {
      return index;
    }
  }
  return -1;
}

bool store_has_node(const Store *store, int nid) {
  return store_find(store, nid) >= 0;
}

Node *store_get(Store *store, int nid) {
  int index = store_find(store, nid);
  if (index < 0) {
    return NULL;
  }
  return &store->nodes[index];
}

bool store_add_node(Store *store, const Node *node) {
  if (store->node_count >= MAX_NODES) {
    return false;
  }
  if (store_has_node(store, node->id)) {
    return false;
  }
  store->nodes[store->node_count] = *node;
  store->node_count += 1;
  return true;
}

bool store_restore_node(Store *store, const Node *node) {
  if (store->node_count >= MAX_NODES) {
    return false;
  }
  if (store_has_node(store, node->id)) {
    return false;
  }
  store->nodes[store->node_count] = *node;
  store->node_count += 1;
  return true;
}

bool store_drop_node(Store *store, int nid) {
  int index = store_find(store, nid);
  if (index < 0) {
    return false;
  }
  if (index < store->node_count - 1) {
    memmove(&store->nodes[index], &store->nodes[index + 1],
            (size_t)(store->node_count - index - 1) * sizeof(Node));
  }
  store->node_count -= 1;
  return true;
}

bool store_has_edge(const Store *store, int src, int dst) {
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].src == src && store->edges[index].dst == dst) {
      return true;
    }
  }
  return false;
}

bool store_add_edge(Store *store, int src, int dst) {
  if (store->edge_count >= MAX_EDGES) {
    return false;
  }
  if (store_has_edge(store, src, dst)) {
    return false;
  }
  store->edges[store->edge_count].src = src;
  store->edges[store->edge_count].dst = dst;
  store->edge_count += 1;
  return true;
}

bool store_drop_edge(Store *store, int src, int dst) {
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].src == src && store->edges[index].dst == dst) {
      if (index < store->edge_count - 1) {
        memmove(&store->edges[index], &store->edges[index + 1],
                (size_t)(store->edge_count - index - 1) * sizeof(Edge));
      }
      store->edge_count -= 1;
      return true;
    }
  }
  return false;
}

int store_drop_incident(Store *store, int nid) {
  int kept = 0;
  int removed = 0;
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].src == nid || store->edges[index].dst == nid) {
      removed += 1;
    } else {
      store->edges[kept] = store->edges[index];
      kept += 1;
    }
  }
  store->edge_count = kept;
  return removed;
}

int store_outgoing(const Store *store, int nid, int *out) {
  int count = 0;
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].src == nid) {
      out[count] = store->edges[index].dst;
      count += 1;
    }
  }
  qsort(out, (size_t)count, sizeof(int), compare_ints);
  return count;
}

int store_incoming(const Store *store, int nid, int *out) {
  int count = 0;
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].dst == nid) {
      out[count] = store->edges[index].src;
      count += 1;
    }
  }
  qsort(out, (size_t)count, sizeof(int), compare_ints);
  return count;
}

int store_all_ids(const Store *store, int *out) {
  for (int index = 0; index < store->node_count; index += 1) {
    out[index] = store->nodes[index].id;
  }
  qsort(out, (size_t)store->node_count, sizeof(int), compare_ints);
  return store->node_count;
}
