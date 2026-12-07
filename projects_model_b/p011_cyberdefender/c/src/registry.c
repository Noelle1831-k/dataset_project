#include "common.h"

static int find_index(const Registry *registry, const char *id) {
  for (int index = 0; index < registry->count; index++) {
    if (strcmp(registry->items[index].id, id) == 0) {
      return index;
    }
  }
  return -1;
}

void reg_init(Registry *registry) {
  registry->count = 0;
  registry->mutations = 0;
}

bool reg_has(const Registry *registry, const char *id) {
  return find_index(registry, id) >= 0;
}

Threat *reg_get(Registry *registry, const char *id) {
  int index = find_index(registry, id);
  if (index < 0) {
    return NULL;
  }
  return &registry->items[index];
}

StatusCode reg_add(Registry *registry, const Threat *threat) {
  if (registry->count >= MAX_RECORDS) {
    return ST_FULL;
  }
  registry->items[registry->count] = *threat;
  registry->count++;
  registry->mutations++;
  return ST_OK;
}

StatusCode reg_put(Registry *registry, const Threat *threat) {
  int index = find_index(registry, threat->id);
  if (index < 0) {
    return reg_add(registry, threat);
  }
  registry->items[index] = *threat;
  registry->mutations++;
  return ST_OK;
}

bool reg_remove(Registry *registry, const char *id) {
  int index = find_index(registry, id);
  if (index < 0) {
    return false;
  }
  for (int scan = index; scan + 1 < registry->count; scan++) {
    registry->items[scan] = registry->items[scan + 1];
  }
  registry->count--;
  registry->mutations++;
  return true;
}

static int compare_id(const void *left, const void *right) {
  const Threat *first = (const Threat *)left;
  const Threat *second = (const Threat *)right;
  return strcmp(first->id, second->id);
}

void reg_snapshot(const Registry *registry, Threat *out, int *count) {
  for (int index = 0; index < registry->count; index++) {
    out[index] = registry->items[index];
  }
  qsort(out, (size_t)registry->count, sizeof(Threat), compare_id);
  *count = registry->count;
}

int reg_count(const Registry *registry) {
  return registry->count;
}
