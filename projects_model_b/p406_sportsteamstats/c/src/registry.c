#include "common.h"

static int reg_compare(const void *left, const void *right) {
  const Team *a = (const Team *)left;
  const Team *b = (const Team *)right;
  return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
  memset(registry, 0, sizeof(*registry));
}

void reg_clear(Registry *registry) {
  for (size_t index = 0; index < registry->team_count; index += 1) {
    dom_team_free(&registry->teams[index]);
  }
  registry->team_count = 0;
  registry->games_total = 0;
}

void reg_free(Registry *registry) {
  reg_clear(registry);
  free(registry->teams);
  registry->teams = NULL;
  registry->team_cap = 0;
}

static bool reg_reserve(Registry *registry, size_t needed) {
  if (needed <= registry->team_cap) return true;
  size_t next_cap = registry->team_cap == 0 ? 8 : registry->team_cap * 2;
  while (next_cap < needed) next_cap *= 2;
  Team *grown = (Team *)realloc(registry->teams, next_cap * sizeof(Team));
  if (grown == NULL) return false;
  registry->teams = grown;
  registry->team_cap = next_cap;
  return true;
}

bool reg_add(Registry *registry, const Team *team) {
  if (reg_find(registry, team->id) != NULL) return false;
  if (!reg_reserve(registry, registry->team_count + 1)) return false;
  Team *slot = &registry->teams[registry->team_count];
  if (!dom_team_clone(team, slot)) return false;
  registry->team_count += 1;
  qsort(registry->teams, registry->team_count, sizeof(Team), reg_compare);
  reg_recount(registry);
  return true;
}

Team *reg_find(Registry *registry, const char *id) {
  for (size_t index = 0; index < registry->team_count; index += 1) {
    if (strcmp(registry->teams[index].id, id) == 0) return &registry->teams[index];
  }
  return NULL;
}

const Team *reg_find_const(const Registry *registry, const char *id) {
  for (size_t index = 0; index < registry->team_count; index += 1) {
    if (strcmp(registry->teams[index].id, id) == 0) return &registry->teams[index];
  }
  return NULL;
}

bool reg_copy(Registry *target, const Registry *source) {
  reg_init(target);
  if (!reg_reserve(target, source->team_count)) return false;
  for (size_t index = 0; index < source->team_count; index += 1) {
    if (!dom_team_clone(&source->teams[index], &target->teams[index])) {
      reg_free(target);
      return false;
    }
    target->team_count += 1;
  }
  target->games_total = source->games_total;
  return true;
}

bool reg_snapshot(const Registry *registry, Registry *target) {
  return reg_copy(target, registry);
}

int64_t reg_recount(Registry *registry) {
  registry->games_total = 0;
  for (size_t index = 0; index < registry->team_count; index += 1) {
    registry->games_total += (int64_t)registry->teams[index].game_count;
  }
  return registry->games_total;
}

size_t reg_count(const Registry *registry) {
  return registry->team_count;
}

int64_t reg_total_games(const Registry *registry) {
  return registry->games_total;
}
