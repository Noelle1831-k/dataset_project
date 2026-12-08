#include "common.h"

static int fighter_id_cmp(const void *left, const void *right) {
  const Fighter *a = (const Fighter *)left;
  const Fighter *b = (const Fighter *)right;
  return strcmp(a->id, b->id);
}

void reg_reset(Registry *registry) { registry->count = 0; }

int reg_add(Registry *registry, const Fighter *fighter) {
  if (registry->count >= MAX_FIGHTERS) return 0;
  if (reg_find(registry, fighter->id) != NULL) return 0;
  registry->items[registry->count] = *fighter;
  registry->count += 1;
  return 1;
}

Fighter *reg_find(Registry *registry, const char *id) {
  for (int i = 0; i < registry->count; ++i) {
    if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
  }
  return NULL;
}

int reg_all(Registry *registry, Fighter *out) {
  memcpy(out, registry->items, (size_t)registry->count * sizeof(Fighter));
  qsort(out, (size_t)registry->count, sizeof(Fighter), fighter_id_cmp);
  return registry->count;
}

void reg_restore(Registry *registry, const Fighter *fighters, int count) {
  if (count < 0) count = 0;
  if (count > MAX_FIGHTERS) count = MAX_FIGHTERS;
  memcpy(registry->items, fighters, (size_t)count * sizeof(Fighter));
  registry->count = count;
  qsort(registry->items, (size_t)count, sizeof(Fighter), fighter_id_cmp);
}
