#include "app.h"

void bf_init(Battlefield *bf) {
  bf_reset(bf, 0, 0, 0, false);
}

void bf_reset(Battlefield *bf, int width, int height, int cap, bool init) {
  bf->width = width;
  bf->height = height;
  bf->capacity = cap;
  bf->count = 0;
  bf->tick = 0;
  bf->kills = 0;
  bf->initialized = init;
}

Unit *bf_get(Battlefield *bf, const char *uid) {
  for (int i = 0; i < bf->count; i += 1) {
    if (strcmp(bf->units[i].uid, uid) == 0) {
      return &bf->units[i];
    }
  }
  return NULL;
}

bool bf_exists(Battlefield *bf, const char *uid) {
  return bf_get(bf, uid) != NULL;
}

bool bf_add(Battlefield *bf, const Unit *unit) {
  if (bf->count >= MAX_UNITS) {
    return false;
  }
  bf->units[bf->count] = *unit;
  bf->count += 1;
  return true;
}

bool bf_remove(Battlefield *bf, const char *uid) {
  for (int i = 0; i < bf->count; i += 1) {
    if (strcmp(bf->units[i].uid, uid) == 0) {
      for (int j = i; j + 1 < bf->count; j += 1) {
        bf->units[j] = bf->units[j + 1];
      }
      bf->count -= 1;
      return true;
    }
  }
  return false;
}

void bf_restore(Battlefield *bf, const Unit *snap) {
  Unit *unit = bf_get(bf, snap->uid);
  if (unit != NULL) {
    *unit = *snap;
    return;
  }
  bf_add(bf, snap);
}

Unit *bf_occupants(Battlefield *bf, int x, int y) {
  for (int i = 0; i < bf->count; i += 1) {
    if (bf->units[i].x == x && bf->units[i].y == y) {
      return &bf->units[i];
    }
  }
  return NULL;
}

int bf_live(Battlefield *bf, Unit *out) {
  int total = 0;
  for (int i = 0; i < bf->count; i += 1) {
    out[total] = bf->units[i];
    total += 1;
  }
  return total;
}
