#include "common.h"

void reg_init(Registry *registry) {
  registry->len = 0;
  registry->total_adds = 0;
}

bool reg_has(const Registry *registry, const char *ident) {
  for (int idx = 0; idx < registry->len; idx += 1) {
    if (strcmp(registry->items[idx].ident, ident) == 0) return true;
  }
  return false;
}

DomDataset *reg_find(Registry *registry, const char *ident) {
  for (int idx = 0; idx < registry->len; idx += 1) {
    if (strcmp(registry->items[idx].ident, ident) == 0) return &registry->items[idx];
  }
  return NULL;
}

StatusCode reg_put(Registry *registry, const DomDataset *dataset) {
  if (registry->len >= MAX_DATASETS) return ST_LIMIT;
  registry->items[registry->len] = *dataset;
  registry->len += 1;
  return ST_OK;
}

int reg_count(const Registry *registry) {
  return registry->len;
}

int reg_evaluated(Registry *registry, DomDataset **out, int cap) {
  int count = 0;
  for (int idx = 0; idx < registry->len && count < cap; idx += 1) {
    if (registry->items[idx].has_eval) {
      out[count] = &registry->items[idx];
      count += 1;
    }
  }
  return count;
}

int64_t reg_total_rows(const Registry *registry) {
  int64_t total = 0;
  for (int idx = 0; idx < registry->len; idx += 1) {
    total += registry->items[idx].nrows;
  }
  return total;
}
