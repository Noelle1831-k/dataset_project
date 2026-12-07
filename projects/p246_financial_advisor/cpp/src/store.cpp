#include "app.hpp"

// Core entity containers, id indexing and bounded history state.

void store_reset(Store &store, long long cash, int capacity) {
  store.tick = 0;
  store.wealth = cash;
  store.capacity = capacity;
  store.clients.clear();
  store.index.clear();
  store.history.clear();
}

void store_reindex(Store &store) {
  store.index.clear();
  for (int i = 0; i < static_cast<int>(store.clients.size()); i++) {
    store.index[store.clients[i].cid] = i;
  }
}

int store_find(const Store &store, int cid) {
  map<int, int>::const_iterator it = store.index.find(cid);
  if (it == store.index.end()) {
    return -1;
  }
  return it->second;
}

Client *store_client(Store &store, int cid) {
  int pos = store_find(store, cid);
  if (pos < 0) {
    return NULL;
  }
  return &store.clients[pos];
}

void store_add(Store &store, const Client &client) {
  store.clients.push_back(client);
  store.index[client.cid] = static_cast<int>(store.clients.size()) - 1;
}

int store_active_count(const Store &store) {
  int total = 0;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      total++;
    }
  }
  return total;
}

void store_push_history(Store &store, const HistoryEntry &entry) {
  store.history.push_back(entry);
  while (static_cast<int>(store.history.size()) > HISTORY_LIMIT) {
    store.history.erase(store.history.begin());
  }
}

bool store_pop_history(Store &store, HistoryEntry &out) {
  if (store.history.empty()) {
    return false;
  }
  out = store.history.back();
  store.history.pop_back();
  return true;
}
