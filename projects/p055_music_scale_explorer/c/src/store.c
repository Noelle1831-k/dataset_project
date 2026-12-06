#include "app.h"

void scale_init(Scale *scale, const char *id, const char *name, int root, const int *degrees, int deg_count) {
  int i = 0;
  copy_text(scale->id, sizeof(scale->id), id);
  copy_text(scale->name, sizeof(scale->name), name);
  scale->root = root;
  scale->deg_count = deg_count;
  scale->plays = 0;
  scale->rev = 1;
  while (i < deg_count) {
    scale->degrees[i] = degrees[i];
    i += 1;
  }
}

int scale_span(const Scale *scale) {
  if (scale->deg_count == 0) {
    return 0;
  }
  int last = scale->degrees[scale->deg_count - 1];
  int first = scale->degrees[0];
  return last - first;
}

int scale_note_at(const Scale *scale, int index) {
  int slot = index % scale->deg_count;
  int base = scale->root + scale->degrees[slot];
  return base % 12;
}

void store_init(Store *store) {
  store->count = 0;
}

int store_find(const Scale *slots, int count, const char *id) {
  int i = 0;
  while (i < count) {
    if (strcmp(slots[i].id, id) == 0) {
      return i;
    }
    i += 1;
  }
  return -1;
}

Scale *store_get(Store *store, const char *id) {
  int idx = store_find(store->slots, store->count, id);
  if (idx < 0) {
    return NULL;
  }
  return &store->slots[idx];
}

int store_insert(Store *store, const Scale *scale) {
  if (store->count >= SCALE_CAPACITY) {
    return 0;
  }
  store->slots[store->count] = *scale;
  store->count += 1;
  return 1;
}

int store_remove(Store *store, const char *id, Scale *gone) {
  int idx = store_find(store->slots, store->count, id);
  if (idx < 0) {
    return 0;
  }
  *gone = store->slots[idx];
  int i = idx;
  while (i + 1 < store->count) {
    store->slots[i] = store->slots[i + 1];
    i += 1;
  }
  store->count -= 1;
  return 1;
}

int store_restore(Store *store, const Scale *scale) {
  if (store->count >= SCALE_CAPACITY) {
    return 0;
  }
  store->slots[store->count] = *scale;
  store->count += 1;
  return 1;
}
