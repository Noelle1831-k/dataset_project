#include "app.h"

static void free_entry(HistoryEntry *entry) {
  if (entry->edges != NULL) {
    free(entry->edges);
    entry->edges = NULL;
  }
}

void history_init(History *history) {
  history->count = 0;
}

static HistoryEntry *push_entry(History *history, int kind) {
  if (history->count >= MAX_HISTORY) {
    free_entry(&history->entries[0]);
    memmove(&history->entries[0], &history->entries[1],
            (size_t)(history->count - 1) * sizeof(HistoryEntry));
    history->count -= 1;
  }
  HistoryEntry *entry = &history->entries[history->count];
  entry->kind = kind;
  entry->a = 0;
  entry->b = 0;
  entry->edges = NULL;
  entry->edge_count = 0;
  entry->node.id = 0;
  entry->node.loc = 0;
  entry->node.name[0] = '\0';
  entry->node.kind[0] = '\0';
  history->count += 1;
  return entry;
}

void history_record_add(History *history, int nid) {
  HistoryEntry *entry = push_entry(history, HIST_ADD);
  entry->a = nid;
}

void history_record_del(History *history, const Node *node, const Edge *edges, int count) {
  HistoryEntry *entry = push_entry(history, HIST_DEL);
  entry->node = *node;
  entry->edge_count = count;
  if (count > 0 && edges != NULL) {
    entry->edges = (Edge *)malloc((size_t)count * sizeof(Edge));
  }
  for (int index = 0; index < count; index += 1) {
    if (entry->edges != NULL) {
      entry->edges[index] = edges[index];
    }
  }
}

void history_record_dep(History *history, int src, int dst) {
  HistoryEntry *entry = push_entry(history, HIST_DEP);
  entry->a = src;
  entry->b = dst;
}

void history_record_undep(History *history, int src, int dst) {
  HistoryEntry *entry = push_entry(history, HIST_UNDEP);
  entry->a = src;
  entry->b = dst;
}

static bool apply_inverse(Store *store, const HistoryEntry *entry) {
  if (entry->kind == HIST_ADD) {
    store_drop_incident(store, entry->a);
    store_drop_node(store, entry->a);
    return true;
  }
  if (entry->kind == HIST_DEL) {
    if (store_get(store, entry->node.id) != NULL) {
      return false;
    }
    store_restore_node(store, &entry->node);
    for (int index = 0; index < entry->edge_count; index += 1) {
      int src = entry->edges[index].src;
      int dst = entry->edges[index].dst;
      if (store_has_node(store, src) && store_has_node(store, dst)) {
        store_add_edge(store, src, dst);
      }
    }
    return true;
  }
  if (entry->kind == HIST_DEP) {
    store_drop_edge(store, entry->a, entry->b);
    return true;
  }
  if (entry->kind == HIST_UNDEP) {
    if (store_has_node(store, entry->a) && store_has_node(store, entry->b)) {
      store_add_edge(store, entry->a, entry->b);
    }
    return true;
  }
  return false;
}

int history_undo(Store *store, History *history, int count) {
  int applied = 0;
  while (applied < count && history->count > 0) {
    HistoryEntry entry = history->entries[history->count - 1];
    history->count -= 1;
    if (apply_inverse(store, &entry)) {
      applied += 1;
    }
    free_entry(&entry);
  }
  return applied;
}
