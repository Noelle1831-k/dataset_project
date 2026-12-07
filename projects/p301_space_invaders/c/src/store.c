#include "app.h"

void worldReset(World *w, int width, int height) {
  w->inited = 1;
  w->width = width;
  w->height = height;
  w->tick = 0;
  w->entityCount = 0;
  w->shotCount = 0;
  w->score = 0;
  w->kills = 0;
  w->losses = 0;
  w->nextPid = 1;
}

Entity *worldFind(World *w, const char *eid) {
  int i = 0;
  while (i < w->entityCount) {
    if (strcmp(w->entities[i].eid, eid) == 0) {
      return &w->entities[i];
    }
    i += 1;
  }
  return NULL;
}

int activeCount(World *w) {
  int n = 0;
  int i = 0;
  while (i < w->entityCount) {
    if (w->entities[i].active) {
      n += 1;
    }
    i += 1;
  }
  return n;
}

int kindCount(World *w, const char *kind) {
  int n = 0;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && strcmp(ent->kind, kind) == 0) {
      n += 1;
    }
    i += 1;
  }
  return n;
}

int clampX(World *w, int val) {
  if (val < 0) {
    return 0;
  }
  if (val > w->width - 1) {
    return w->width - 1;
  }
  return val;
}

int clampY(World *w, int val) {
  if (val < 0) {
    return 0;
  }
  if (val > w->height - 1) {
    return w->height - 1;
  }
  return val;
}
