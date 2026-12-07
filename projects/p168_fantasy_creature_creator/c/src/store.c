#include "app.h"

static int cmp_cid(const void *left, const void *right) {
  const Creature *a = (const Creature *)left;
  const Creature *b = (const Creature *)right;
  return strcmp(a->cid, b->cid);
}

void world_init(World *world) {
  world->initialized = false;
  world->capacity = 0;
  world->budget = 0;
  world->total_cost = 0;
  world->count = 0;
  world->history_len = 0;
}

void world_reset(World *world, int capacity, int budget) {
  world->initialized = true;
  world->capacity = capacity;
  world->budget = budget;
  world->total_cost = 0;
  world->count = 0;
  world->history_len = 0;
}

Creature *world_find(World *world, const char *cid) {
  for (int i = 0; i < world->count; ++i) {
    if (strcmp(world->items[i].cid, cid) == 0) {
      return &world->items[i];
    }
  }
  return NULL;
}

bool world_insert(World *world, const Creature *creature) {
  if (world->count >= MAX_ITEMS) {
    return false;
  }
  if (world_find(world, creature->cid) != NULL) {
    return false;
  }
  world->items[world->count] = *creature;
  world->count += 1;
  world->total_cost += creature->cost;
  return true;
}

bool world_remove(World *world, const char *cid, Creature *out) {
  for (int i = 0; i < world->count; ++i) {
    if (strcmp(world->items[i].cid, cid) == 0) {
      *out = world->items[i];
      for (int j = i; j + 1 < world->count; ++j) {
        world->items[j] = world->items[j + 1];
      }
      world->count -= 1;
      world->total_cost -= out->cost;
      return true;
    }
  }
  return false;
}

bool world_is_full(const World *world) {
  return world->count >= world->capacity;
}

int world_free_budget(const World *world) {
  return world->budget - world->total_cost;
}

int world_snapshot(World *world, Creature *out) {
  int n = world->count;
  for (int i = 0; i < n; ++i) {
    out[i] = world->items[i];
  }
  qsort(out, (size_t)n, sizeof(Creature), cmp_cid);
  return n;
}
