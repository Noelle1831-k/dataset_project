#include "common.h"

void reg_init(Registry *registry) {
  memset(registry, 0, sizeof(Registry));
}

void reg_add_hero(Registry *registry, const Hero *hero) {
  if (registry->hero_count >= MAX_HEROES) {
    return;
  }
  registry->heroes[registry->hero_count] = *hero;
  registry->hero_count++;
}

void reg_add_villain(Registry *registry, const Villain *villain) {
  if (registry->villain_count >= MAX_VILLAINS) {
    return;
  }
  registry->villains[registry->villain_count] = *villain;
  registry->villain_count++;
}

Hero *reg_find_hero(Registry *registry, const char *hid) {
  for (int i = 0; i < registry->hero_count; i++) {
    if (strcmp(registry->heroes[i].hid, hid) == 0) {
      return &registry->heroes[i];
    }
  }
  return NULL;
}

Villain *reg_find_villain(Registry *registry, const char *vid) {
  for (int i = 0; i < registry->villain_count; i++) {
    if (strcmp(registry->villains[i].vid, vid) == 0) {
      return &registry->villains[i];
    }
  }
  return NULL;
}

int reg_hero_count(const Registry *registry) {
  return registry->hero_count;
}

int reg_villain_count(const Registry *registry) {
  return registry->villain_count;
}

int reg_defeated_count(const Registry *registry) {
  int total = 0;
  for (int i = 0; i < registry->villain_count; i++) {
    if (dom_villain_defeated(&registry->villains[i])) {
      total++;
    }
  }
  return total;
}
