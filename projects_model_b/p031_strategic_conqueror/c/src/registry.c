#include "common.h"

void reg_reset(Registry *registry, int regions) {
  Territory world[MAX_REGIONS];
  dom_make_world(world, regions);
  registry->count = regions;
  for (int i = 0; i < regions; ++i) {
    dom_clone(&registry->items[i], &world[i]);
  }
}

Territory *reg_get(Registry *registry, int tid) {
  for (int i = 0; i < registry->count; ++i) {
    if (registry->items[i].tid == tid) return &registry->items[i];
  }
  return NULL;
}

int reg_all(const Registry *registry, Territory *rows) {
  for (int i = 0; i < registry->count; ++i) {
    dom_clone(&rows[i], &registry->items[i]);
  }
  return registry->count;
}

int reg_owned(const Registry *registry, Territory *rows) {
  int count = 0;
  for (int i = 0; i < registry->count; ++i) {
    if (registry->items[i].owner == 1) {
      dom_clone(&rows[count], &registry->items[i]);
      count += 1;
    }
  }
  return count;
}

int reg_count(const Registry *registry) {
  return registry->count;
}

int reg_owned_count(const Registry *registry) {
  int count = 0;
  for (int i = 0; i < registry->count; ++i) {
    if (registry->items[i].owner == 1) count += 1;
  }
  return count;
}

int64_t reg_total_value(const Registry *registry, int owner) {
  int64_t total = 0;
  for (int i = 0; i < registry->count; ++i) {
    if (owner < 0 || registry->items[i].owner == owner) total += registry->items[i].value;
  }
  return total;
}

int64_t reg_total_power(const Registry *registry, int owner) {
  int64_t total = 0;
  for (int i = 0; i < registry->count; ++i) {
    if (owner < 0 || registry->items[i].owner == owner) total += dom_power(&registry->items[i]);
  }
  return total;
}

void reg_snapshot(const Registry *registry, Frame *frame) {
  frame->count = registry->count;
  for (int i = 0; i < registry->count; ++i) {
    dom_clone(&frame->world[i], &registry->items[i]);
  }
}

void reg_restore(Registry *registry, const Frame *frame) {
  registry->count = frame->count;
  for (int i = 0; i < frame->count; ++i) {
    dom_clone(&registry->items[i], &frame->world[i]);
  }
}
