#include "app.h"

void take_snapshot(const World *world, Snapshot *out) {
  out->tick = world->tick;
  out->count = world->count;
  clone_cars(world->cars, world->count, out->cars);
}

int record_history(World *world) {
  if (world->hist_len >= MAX_HISTORY) {
    for (int i = 1; i < MAX_HISTORY; i += 1) {
      world->history[i - 1] = world->history[i];
    }
    world->hist_len = MAX_HISTORY - 1;
  }
  take_snapshot(world, &world->history[world->hist_len]);
  world->hist_len += 1;
  return world->hist_len;
}

void restore_snapshot(World *world, const Snapshot *snap) {
  world->tick = snap->tick;
  world->count = snap->count;
  clone_cars(snap->cars, snap->count, world->cars);
}

int history_depth(const World *world) {
  return world->hist_len;
}

const char *undo_last(World *world, int k) {
  if (world->hist_len == 0) {
    return "UNDO_EMPTY";
  }
  if (k < 1 || k > world->hist_len) {
    return "BAD_ARGS";
  }
  int replay = 0;
  while (replay < k) {
    Snapshot snap = world->history[world->hist_len - 1];
    world->hist_len -= 1;
    restore_snapshot(world, &snap);
    replay += 1;
  }
  return NULL;
}

void clear_history(World *world) {
  world->hist_len = 0;
}
