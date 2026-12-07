#include "app.hpp"

// Undo/rollback stack: pop the newest record and replay its inverse state.

static string undo_add(Store &store, const HistoryEntry &entry) {
  int pos = store_find(store, entry.cid);
  if (pos >= 0) {
    store.clients.erase(store.clients.begin() + pos);
    store_reindex(store);
  }
  return entry.kind;
}

static string undo_advise(Store &store, const HistoryEntry &entry) {
  Client *client = store_client(store, entry.cid);
  if (client != NULL) {
    for (int i = 0; i < BUCKETS; i++) {
      client->alloc[i] = entry.before_alloc[i];
    }
    client->score = entry.before_score;
  }
  return entry.kind;
}

static string undo_delete(Store &store, const HistoryEntry &entry) {
  Client *client = store_client(store, entry.cid);
  if (client != NULL) {
    client->active = entry.before_active;
  }
  return entry.kind;
}

static string undo_step(Store &store, const HistoryEntry &entry) {
  store.tick = entry.before_tick;
  store.wealth = entry.before_wealth;
  size_t i = 0;
  while (i < entry.caps.size()) {
    int cid = entry.caps[i].first;
    long long cap = entry.caps[i].second;
    Client *client = store_client(store, cid);
    if (client != NULL) {
      client->capital = cap;
    }
    i++;
  }
  return entry.kind;
}

string record_undo(Store &store) {
  HistoryEntry entry;
  if (!store_pop_history(store, entry)) {
    return "";
  }
  if (entry.kind == "ADDCLIENT") {
    return undo_add(store, entry);
  }
  if (entry.kind == "ADVISE") {
    return undo_advise(store, entry);
  }
  if (entry.kind == "DELCLIENT") {
    return undo_delete(store, entry);
  }
  if (entry.kind == "STEP") {
    return undo_step(store, entry);
  }
  return "";
}

int history_depth(const Store &store) {
  return static_cast<int>(store.history.size());
}
