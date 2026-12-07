#include "app.h"

void historyPush(History *h, World *w) {
  int idx = (h->start + h->count) % HISTORY_SLOTS;
  Snapshot *snap = &h->stack[idx];
  snap->width = w->width;
  snap->height = w->height;
  snap->tick = w->tick;
  snap->score = w->score;
  snap->kills = w->kills;
  snap->losses = w->losses;
  snap->nextPid = w->nextPid;
  snap->entityCount = w->entityCount;
  snap->shotCount = w->shotCount;
  int i = 0;
  while (i < w->entityCount) {
    snap->entities[i] = w->entities[i];
    i += 1;
  }
  i = 0;
  while (i < w->shotCount) {
    snap->shots[i] = w->shots[i];
    i += 1;
  }
  h->count += 1;
}

void historyCommit(History *h) {
  if (h->count > MAX_UNDO_DEPTH) {
    h->start = (h->start + 1) % HISTORY_SLOTS;
    h->count = MAX_UNDO_DEPTH;
  }
}

void historyCancel(History *h) {
  if (h->count > 0) {
    h->count -= 1;
  }
}

int historyDepth(History *h) {
  return h->count;
}

void historyClear(History *h) {
  h->start = 0;
  h->count = 0;
}

void historyRestore(World *w, Snapshot *snap) {
  w->width = snap->width;
  w->height = snap->height;
  w->tick = snap->tick;
  w->score = snap->score;
  w->kills = snap->kills;
  w->losses = snap->losses;
  w->nextPid = snap->nextPid;
  w->entityCount = snap->entityCount;
  w->shotCount = snap->shotCount;
  int i = 0;
  while (i < snap->entityCount) {
    w->entities[i] = snap->entities[i];
    i += 1;
  }
  i = 0;
  while (i < snap->shotCount) {
    w->shots[i] = snap->shots[i];
    i += 1;
  }
}

int undoCommand(World *w, History *h, long long n) {
  if (n > (long long)h->count) {
    printf("ERR LIMIT\n");
    return 1;
  }
  long long applied = 0;
  while (applied < n && h->count > 0) {
    int idx = (h->start + h->count - 1) % HISTORY_SLOTS;
    Snapshot *snap = &h->stack[idx];
    historyRestore(w, snap);
    h->count -= 1;
    applied += 1;
  }
  if (applied == 0) {
    printf("ERR LIMIT\n");
    return 1;
  }
  printf("OK UNDO %lld\n", applied);
  return 0;
}
