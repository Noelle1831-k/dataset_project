#include "app.h"

static int *path_rows = NULL;

static bool ensure_path_buffer(void) {
  if (path_rows == NULL) {
    path_rows = (int *)malloc((size_t)MAX_NODES * (size_t)MAX_NODES * sizeof(int));
  }
  return path_rows != NULL;
}

static int compare_path(const int *left, int left_len, const int *right, int right_len) {
  int bound = left_len < right_len ? left_len : right_len;
  for (int index = 0; index < bound; index += 1) {
    if (left[index] != right[index]) {
      return left[index] < right[index] ? -1 : 1;
    }
  }
  if (left_len == right_len) {
    return 0;
  }
  return left_len < right_len ? -1 : 1;
}

int reverse_reach(const Store *store, int origin, int *out) {
  int queue[MAX_NODES];
  bool seen[MAX_NODES];
  for (int index = 0; index < store->node_count; index += 1) {
    seen[index] = false;
  }
  int origin_slot = store_find(store, origin);
  if (origin_slot >= 0) {
    seen[origin_slot] = true;
  }
  queue[0] = origin;
  int head = 0;
  int tail = 1;
  while (head < tail) {
    int current = queue[head];
    head += 1;
    int preds[MAX_NODES];
    int pred_count = store_incoming(store, current, preds);
    for (int index = 0; index < pred_count; index += 1) {
      int slot = store_find(store, preds[index]);
      if (slot >= 0 && !seen[slot]) {
        seen[slot] = true;
        queue[tail] = preds[index];
        tail += 1;
      }
    }
  }
  int count = 0;
  for (int index = 0; index < tail; index += 1) {
    if (queue[index] != origin) {
      out[count] = queue[index];
      count += 1;
    }
  }
  for (int i = 1; i < count; i += 1) {
    int key = out[i];
    int j = i - 1;
    while (j >= 0 && out[j] > key) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = key;
  }
  return count;
}

bool reaches(const Store *store, int start, int target) {
  int stack[MAX_NODES];
  bool seen[MAX_NODES];
  for (int index = 0; index < store->node_count; index += 1) {
    seen[index] = false;
  }
  int top = 0;
  stack[top] = start;
  top += 1;
  while (top > 0) {
    top -= 1;
    int current = stack[top];
    if (current == target) {
      return true;
    }
    int slot = store_find(store, current);
    if (slot < 0 || seen[slot]) {
      continue;
    }
    seen[slot] = true;
    int children[MAX_NODES];
    int child_count = store_outgoing(store, current, children);
    for (int index = 0; index < child_count; index += 1) {
      int child_slot = store_find(store, children[index]);
      if (child_slot >= 0 && !seen[child_slot]) {
        stack[top] = children[index];
        top += 1;
      }
    }
  }
  return false;
}

static int cycle_through(const Store *store, int start, int *out) {
  if (!ensure_path_buffer()) {
    return 0;
  }
  int start_slot = store_find(store, start);
  if (start_slot < 0) {
    return 0;
  }
  bool visited[MAX_NODES];
  bool in_next[MAX_NODES];
  int lengths[MAX_NODES];
  for (int index = 0; index < store->node_count; index += 1) {
    visited[index] = false;
    in_next[index] = false;
  }
  visited[start_slot] = true;
  path_rows[start_slot * MAX_NODES] = start;
  lengths[start_slot] = 1;
  int layer[MAX_NODES];
  int layer_count = 1;
  layer[0] = start_slot;
  int next_layer[MAX_NODES];
  int next_count = 0;
  int returning[MAX_NODES + 1];
  int returning_len = 0;
  bool has_return = false;
  int depth = 0;
  while (layer_count > 0 && depth < MAX_NODES) {
    next_count = 0;
    for (int index = 0; index < layer_count; index += 1) {
      int slot = layer[index];
      int *path = &path_rows[slot * MAX_NODES];
      int path_len = lengths[slot];
      int children[MAX_NODES];
      int child_count = store_outgoing(store, store->nodes[slot].id, children);
      for (int child = 0; child < child_count; child += 1) {
        int dst = children[child];
        if (dst == start) {
          if (depth + 1 >= 2) {
            int candidate[MAX_NODES + 1];
            for (int pos = 0; pos < path_len; pos += 1) {
              candidate[pos] = path[pos];
            }
            candidate[path_len] = start;
            int candidate_len = path_len + 1;
            if (!has_return || compare_path(candidate, candidate_len, returning, returning_len) < 0) {
              for (int pos = 0; pos < candidate_len; pos += 1) {
                returning[pos] = candidate[pos];
              }
              returning_len = candidate_len;
              has_return = true;
            }
          }
          continue;
        }
        int dst_slot = store_find(store, dst);
        if (dst <= start || dst_slot < 0 || visited[dst_slot]) {
          continue;
        }
        int extended_len = path_len + 1;
        int *row = &path_rows[dst_slot * MAX_NODES];
        if (!in_next[dst_slot]) {
          for (int pos = 0; pos < path_len; pos += 1) {
            row[pos] = path[pos];
          }
          row[path_len] = dst;
          lengths[dst_slot] = extended_len;
          in_next[dst_slot] = true;
          next_layer[next_count] = dst_slot;
          next_count += 1;
        } else {
          int compare_len = extended_len < lengths[dst_slot] ? extended_len : lengths[dst_slot];
          bool smaller = false;
          for (int pos = 0; pos < compare_len; pos += 1) {
            int candidate_value = pos < path_len ? path[pos] : dst;
            if (candidate_value != row[pos]) {
              smaller = candidate_value < row[pos];
              break;
            }
          }
          if (smaller) {
            for (int pos = 0; pos < path_len; pos += 1) {
              row[pos] = path[pos];
            }
            row[path_len] = dst;
            lengths[dst_slot] = extended_len;
          }
        }
      }
    }
    if (has_return) {
      int count = returning_len - 1;
      for (int pos = 0; pos < count; pos += 1) {
        out[pos] = returning[pos];
      }
      return count;
    }
    for (int index = 0; index < next_count; index += 1) {
      visited[next_layer[index]] = true;
    }
    for (int index = 0; index < next_count; index += 1) {
      layer[index] = next_layer[index];
      in_next[next_layer[index]] = false;
    }
    layer_count = next_count;
    depth += 1;
  }
  return 0;
}

int find_cycle(const Store *store, int *out) {
  int ids[MAX_NODES];
  int id_count = store_all_ids(store, ids);
  int best[MAX_NODES];
  int best_len = 0;
  bool found = false;
  for (int index = 0; index < id_count; index += 1) {
    int cycle[MAX_NODES];
    int length = cycle_through(store, ids[index], cycle);
    if (length == 0) {
      continue;
    }
    if (!found || length < best_len ||
        (length == best_len && compare_path(cycle, length, best, best_len) < 0)) {
      for (int pos = 0; pos < length; pos += 1) {
        best[pos] = cycle[pos];
      }
      best_len = length;
      found = true;
    }
  }
  if (!found) {
    return 0;
  }
  for (int pos = 0; pos < best_len; pos += 1) {
    out[pos] = best[pos];
  }
  return best_len;
}

int nodes_on_cycle(const Store *store) {
  int ids[MAX_NODES];
  int id_count = store_all_ids(store, ids);
  int count = 0;
  for (int index = 0; index < id_count; index += 1) {
    int children[MAX_NODES];
    int child_count = store_outgoing(store, ids[index], children);
    for (int child = 0; child < child_count; child += 1) {
      if (reaches(store, children[child], ids[index])) {
        count += 1;
        break;
      }
    }
  }
  return count;
}

int ids_of_kind(const Store *store, const char *kind, int *out) {
  int count = 0;
  for (int index = 0; index < store->node_count; index += 1) {
    if (strcmp(store->nodes[index].kind, kind) == 0) {
      out[count] = store->nodes[index].id;
      count += 1;
    }
  }
  for (int i = 1; i < count; i += 1) {
    int key = out[i];
    int j = i - 1;
    while (j >= 0 && out[j] > key) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = key;
  }
  return count;
}
