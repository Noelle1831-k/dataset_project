#include "app.h"

/* Undo/rollback stack: pop the newest record and replay its inverse state. */

static const char *undo_add(Store *store, const HistoryEntry *entry) {
  int pos = store_find(store, entry->cid);
  if (pos >= 0) {
    for (int i = pos; i + 1 < store->client_count; i++) {
      store->clients[i] = store->clients[i + 1];
    }
    store->client_count--;
  }
  return "ADDCLIENT";
}

static const char *undo_advise(Store *store, const HistoryEntry *entry) {
  Client *client = store_client(store, entry->cid);
  if (client != NULL) {
    for (int i = 0; i < BUCKETS; i++) {
      client->alloc[i] = entry->before_alloc[i];
    }
    client->score = entry->before_score;
  }
  return "ADVISE";
}

static const char *undo_delete(Store *store, const HistoryEntry *entry) {
  Client *client = store_client(store, entry->cid);
  if (client != NULL) {
    client->active = entry->before_active;
  }
  return "DELCLIENT";
}

static const char *undo_step(Store *store, const HistoryEntry *entry) {
  store->tick = entry->before_tick;
  store->wealth = entry->before_wealth;
  for (int i = 0; i < entry->cap_count; i++) {
    int cid = entry->cap_cids[i];
    long long cap = entry->cap_values[i];
    Client *client = store_client(store, cid);
    if (client != NULL) {
      client->capital = cap;
    }
  }
  return "STEP";
}

const char *record_undo(Store *store) {
  HistoryEntry entry;
  if (!store_pop_history(store, &entry)) {
    return "";
  }
  if (entry.kind == KIND_ADD) {
    return undo_add(store, &entry);
  }
  if (entry.kind == KIND_ADVISE) {
    return undo_advise(store, &entry);
  }
  if (entry.kind == KIND_DELETE) {
    return undo_delete(store, &entry);
  }
  if (entry.kind == KIND_STEP) {
    return undo_step(store, &entry);
  }
  return "";
}

int history_depth(const Store *store) {
  return store->history_count;
}
