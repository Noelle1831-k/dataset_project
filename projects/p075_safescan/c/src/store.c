#include "app.h"

void store_init(Store *store) {
  store->count = 0;
  store->threshold = DEFAULT_THRESHOLD;
  store->alerts = 0;
  store->hist_count = 0;
  memset(store->used, 0, sizeof(store->used));
}

Item *find_item(Store *store, int id) {
  if (id < 1 || id >= MAX_ID) {
    return NULL;
  }
  if (store->used[id] == 0) {
    return NULL;
  }
  return &store->slots[id];
}

void put_item(Store *store, const Item *item) {
  if (item->id < 1 || item->id >= MAX_ID) {
    return;
  }
  store->slots[item->id] = *item;
  if (store->used[item->id] == 0) {
    store->used[item->id] = 1;
    store->count += 1;
  }
}

int remove_item(Store *store, int id) {
  if (id < 1 || id >= MAX_ID) {
    return 0;
  }
  if (store->used[id] == 0) {
    return 0;
  }
  store->used[id] = 0;
  store->count -= 1;
  return 1;
}

void push_history(Store *store, const char *action, const Item *snapshot, int item_id) {
  if (store->hist_count >= MAX_HISTORY) {
    for (int i = 1; i < MAX_HISTORY; i += 1) {
      store->history[i - 1] = store->history[i];
    }
    store->hist_count = MAX_HISTORY - 1;
  }
  Entry *entry = &store->history[store->hist_count];
  strncpy(entry->action, action, sizeof(entry->action) - 1);
  entry->action[sizeof(entry->action) - 1] = '\0';
  entry->has_item = snapshot != NULL ? 1 : 0;
  entry->alerts = store->alerts;
  entry->threshold = store->threshold;
  entry->item_id = item_id;
  if (snapshot != NULL) {
    entry->item = *snapshot;
    entry->item_id = snapshot->id;
  }
  store->hist_count += 1;
}

int collect_items(Store *store, Item **rows) {
  int count = 0;
  for (int id = 1; id < MAX_ID; id += 1) {
    if (store->used[id] != 0 && count < store->count) {
      rows[count] = &store->slots[id];
      count += 1;
    }
  }
  return count;
}
