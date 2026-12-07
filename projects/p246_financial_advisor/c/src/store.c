#include "app.h"

/* Core entity containers, id indexing and bounded history state. */

void store_reset(Store *store, long long cash, int capacity) {
  store->tick = 0;
  store->wealth = cash;
  store->capacity = capacity;
  store->client_count = 0;
  store->history_count = 0;
}

int store_find(const Store *store, int cid) {
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].cid == cid) {
      return i;
    }
  }
  return -1;
}

Client *store_client(Store *store, int cid) {
  int pos = store_find(store, cid);
  if (pos < 0) {
    return NULL;
  }
  return &store->clients[pos];
}

void store_add(Store *store, const Client *client) {
  if (store->client_count >= MAX_CLIENTS) {
    return;
  }
  store->clients[store->client_count] = *client;
  store->client_count++;
}

int store_active_count(const Store *store) {
  int total = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      total++;
    }
  }
  return total;
}

void store_push_history(Store *store, const HistoryEntry *entry) {
  if (store->history_count >= HISTORY_LIMIT) {
    for (int i = 1; i < store->history_count; i++) {
      store->history[i - 1] = store->history[i];
    }
    store->history_count--;
  }
  store->history[store->history_count] = *entry;
  store->history_count++;
}

bool store_pop_history(Store *store, HistoryEntry *out) {
  if (store->history_count <= 0) {
    return false;
  }
  *out = store->history[store->history_count - 1];
  store->history_count--;
  return true;
}
