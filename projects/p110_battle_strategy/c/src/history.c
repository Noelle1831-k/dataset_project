#include "app.h"

void history_init(History *log) {
  log->count = 0;
}

void history_push(History *log, const World *world) {
  if (log->count < MAX_HISTORY) {
    log->snapshots[log->count] = *world;
    log->count += 1;
    return;
  }
  int i = 1;
  while (i < MAX_HISTORY) {
    log->snapshots[i - 1] = log->snapshots[i];
    i += 1;
  }
  log->snapshots[MAX_HISTORY - 1] = *world;
}

int history_undo(World *world, History *log) {
  if (log->count == 0) {
    return -1;
  }
  log->count -= 1;
  *world = log->snapshots[log->count];
  return log->count;
}
