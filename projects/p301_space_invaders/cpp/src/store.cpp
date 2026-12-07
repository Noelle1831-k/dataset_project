#include "app.hpp"

using namespace std;

void worldReset(World &w, int width, int height) {
  w.inited = 1;
  w.width = width;
  w.height = height;
  w.tick = 0;
  w.entities.clear();
  w.shots.clear();
  w.score = 0;
  w.kills = 0;
  w.losses = 0;
  w.nextPid = 1;
}

Entity *worldFind(World &w, const string &eid) {
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    if (w.entities[i].eid == eid) {
      return &w.entities[i];
    }
  }
  return NULL;
}

Shot *worldFindShot(World &w, int pid) {
  for (size_t i = 0; i < w.shots.size(); i += 1) {
    if (w.shots[i].pid == pid) {
      return &w.shots[i];
    }
  }
  return NULL;
}

int activeCount(World &w) {
  int n = 0;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    if (w.entities[i].active) {
      n += 1;
    }
  }
  return n;
}

int kindCount(World &w, const string &kind) {
  int n = 0;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    const Entity &ent = w.entities[i];
    if (ent.active && ent.kind == kind) {
      n += 1;
    }
  }
  return n;
}

int clampX(World &w, int val) {
  if (val < 0) {
    return 0;
  }
  if (val > w.width - 1) {
    return w.width - 1;
  }
  return val;
}

int clampY(World &w, int val) {
  if (val < 0) {
    return 0;
  }
  if (val > w.height - 1) {
    return w.height - 1;
  }
  return val;
}
