#include "common.h"

void reg_init(Registry *registry) { registry->n = 0; }
void reg_clear(Registry *registry) { registry->n = 0; }

Facility *reg_get(Registry *registry, const char *id) {
  for (int i = 0; i < registry->n; ++i) if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
  return NULL;
}

StatusCode reg_add(Registry *registry, Facility facility) {
  if (registry->n >= MAX_FACILITIES) return ST_FULL;
  registry->items[registry->n] = facility;
  registry->n += 1;
  return ST_OK;
}

Facility *reg_update(Registry *registry, const char *id, int64_t appeal, int64_t capacity) {
  Facility *facility = reg_get(registry, id);
  if (facility == NULL) return NULL;
  facility->appeal = appeal;
  facility->capacity = capacity;
  return facility;
}

bool reg_remove(Registry *registry, const char *id) {
  for (int i = 0; i < registry->n; ++i) {
    if (strcmp(registry->items[i].id, id) == 0) {
      if (i + 1 < registry->n) memmove(&registry->items[i], &registry->items[i + 1], (size_t)(registry->n - i - 1) * sizeof(Facility));
      registry->n -= 1;
      return true;
    }
  }
  return false;
}

size_t reg_count(const Registry *registry) { return (size_t)registry->n; }
