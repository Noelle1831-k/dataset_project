#include "common.h"

static bool srch_matches(const Hero *hero, int64_t min_damage) {
  return hero->total_damage >= min_damage;
}

static bool srch_before(const Hero *left, const Hero *right) {
  if (left->total_damage != right->total_damage) {
    return left->total_damage > right->total_damage;
  }
  if (left->power != right->power) {
    return left->power > right->power;
  }
  return strcmp(left->hid, right->hid) < 0;
}

int srch_top_heroes(Registry *registry, int64_t limit, int64_t min_damage,
                    Hero *out[], int capacity) {
  int count = 0;
  for (int i = 0; i < registry->hero_count; i++) {
    Hero *hero = &registry->heroes[i];
    if (!srch_matches(hero, min_damage) || count >= capacity) {
      continue;
    }
    int pos = count;
    while (pos > 0 && srch_before(hero, out[pos - 1])) {
      out[pos] = out[pos - 1];
      pos--;
    }
    out[pos] = hero;
    count++;
  }
  if ((int64_t)count > limit) {
    count = (int)limit;
  }
  return count;
}
