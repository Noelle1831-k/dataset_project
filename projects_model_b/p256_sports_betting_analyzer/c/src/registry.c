#include "common.h"

static int status_index(const char *status) {
  if (strcmp(status, "OPEN") == 0) return 0;
  if (strcmp(status, "VOID") == 0) return 1;
  if (strcmp(status, "SETTLED") == 0) return 2;
  return -1;
}

static void recount(Registry *registry) {
  registry->status_counts[0] = 0;
  registry->status_counts[1] = 0;
  registry->status_counts[2] = 0;
  for (int i = 0; i < registry->count; ++i) {
    int index = status_index(registry->items[i].status);
    if (index >= 0) registry->status_counts[index] += 1;
  }
}

void reg_init(Registry *registry) {
  registry->count = 0;
  registry->status_counts[0] = 0;
  registry->status_counts[1] = 0;
  registry->status_counts[2] = 0;
}

bool reg_contains(const Registry *registry, const char *id) {
  for (int i = 0; i < registry->count; ++i) {
    if (strcmp(registry->items[i].id, id) == 0) return true;
  }
  return false;
}

const Match *reg_get(const Registry *registry, const char *id) {
  for (int i = 0; i < registry->count; ++i) {
    if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
  }
  return NULL;
}

int reg_count(const Registry *registry) { return registry->count; }

int reg_status_count(const Registry *registry, const char *status) {
  int index = status_index(status);
  return index < 0 ? 0 : registry->status_counts[index];
}

StatusCode reg_add(Registry *registry, const Match *match) {
  if (reg_contains(registry, match->id)) return ST_DUPLICATE;
  if (registry->count >= MAX_MATCHES) return ST_LIMIT;
  registry->items[registry->count++] = *match;
  int index = status_index(match->status);
  if (index >= 0) registry->status_counts[index] += 1;
  return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Match *match, Match *out) {
  for (int i = 0; i < registry->count; ++i) {
    if (strcmp(registry->items[i].id, match->id) == 0) {
      Match old = registry->items[i];
      int old_index = status_index(old.status);
      int new_index = status_index(match->status);
      if (old_index >= 0) registry->status_counts[old_index] -= 1;
      if (new_index >= 0) registry->status_counts[new_index] += 1;
      registry->items[i] = *match;
      *out = *match;
      return ST_OK;
    }
  }
  return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *registry, const char *id, Match *out) {
  for (int i = 0; i < registry->count; ++i) {
    if (strcmp(registry->items[i].id, id) == 0) {
      Match removed = registry->items[i];
      int index = status_index(removed.status);
      if (index >= 0) registry->status_counts[index] -= 1;
      for (int j = i; j < registry->count - 1; ++j) {
        registry->items[j] = registry->items[j + 1];
      }
      registry->count -= 1;
      *out = removed;
      return ST_OK;
    }
  }
  return ST_NOT_FOUND;
}

void reg_all(const Registry *registry, Match *out, int *count) {
  for (int i = 0; i < registry->count; ++i) out[i] = registry->items[i];
  *count = registry->count;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
  out->count = registry->count;
  for (int i = 0; i < registry->count; ++i) out->items[i] = registry->items[i];
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
  registry->count = snapshot->count;
  for (int i = 0; i < snapshot->count; ++i) registry->items[i] = snapshot->items[i];
  recount(registry);
}
