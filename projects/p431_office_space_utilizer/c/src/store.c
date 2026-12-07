#include "app.h"

int room_bps(const Room *room) {
  if (room->capacity <= 0) {
    return 0;
  }
  return (room->occupancy * 10000) / room->capacity;
}

int room_idle(const Room *room) {
  return room->capacity - room->occupancy;
}

int store_size(const Store *store) {
  return store->count;
}

static int find_room(const Store *store, const char *id) {
  for (int i = 0; i < store->count; i += 1) {
    if (strcmp(store->rooms[i].id, id) == 0) {
      return i;
    }
  }
  return -1;
}

bool store_has(const Store *store, const char *id) {
  return find_room(store, id) >= 0;
}

Room *store_get(Store *store, const char *id) {
  int slot = find_room(store, id);
  if (slot < 0) {
    return NULL;
  }
  return &store->rooms[slot];
}

bool store_insert(Store *store, const Room *room) {
  if (store->count >= MAX_ROOMS) {
    return false;
  }
  if (store_has(store, room->id)) {
    return false;
  }
  store->rooms[store->count] = *room;
  store->count += 1;
  return true;
}

bool store_drop(Store *store, const char *id) {
  int slot = find_room(store, id);
  if (slot < 0) {
    return false;
  }
  for (int i = slot; i < store->count - 1; i += 1) {
    store->rooms[i] = store->rooms[i + 1];
  }
  store->count -= 1;
  return true;
}

bool store_snapshot(const Store *store, const char *id, Room *out) {
  int slot = find_room(store, id);
  if (slot < 0) {
    return false;
  }
  *out = store->rooms[slot];
  return true;
}

bool store_restore(Store *store, const Room *snap) {
  int slot = find_room(store, snap->id);
  if (slot >= 0) {
    store->rooms[slot] = *snap;
    return true;
  }
  if (store->count >= MAX_ROOMS) {
    return false;
  }
  store->rooms[store->count] = *snap;
  store->count += 1;
  return true;
}

int store_copy_rooms(const Store *store, Room *out, int limit) {
  int total = store->count;
  if (total > limit) {
    total = limit;
  }
  for (int i = 0; i < total; i += 1) {
    out[i] = store->rooms[i];
  }
  return total;
}

int compare_room_id(const void *left, const void *right) {
  const Room *a = (const Room *)left;
  const Room *b = (const Room *)right;
  return strcmp(a->id, b->id);
}

int compare_room_score(const void *left, const void *right) {
  const Room *a = (const Room *)left;
  const Room *b = (const Room *)right;
  int score_a = room_bps(a);
  int score_b = room_bps(b);
  if (score_a != score_b) {
    return score_b - score_a;
  }
  return strcmp(a->id, b->id);
}
