#include "common.h"

static void dom_copy(char *dst, size_t cap, const char *src) {
  snprintf(dst, cap, "%s", src);
}

Hero dom_make_hero(const char *hid, const char *name, int64_t power, int64_t agility, int64_t energy) {
  Hero hero;
  memset(&hero, 0, sizeof(hero));
  dom_copy(hero.hid, sizeof(hero.hid), hid);
  dom_copy(hero.name, sizeof(hero.name), name);
  hero.power = power;
  hero.agility = agility;
  hero.energy = energy;
  hero.energy_max = energy;
  return hero;
}

Villain dom_make_villain(const char *vid, int64_t hp, int64_t armor, int64_t threat) {
  Villain villain;
  memset(&villain, 0, sizeof(villain));
  dom_copy(villain.vid, sizeof(villain.vid), vid);
  villain.hp = hp;
  villain.hp_max = hp;
  villain.armor = armor;
  villain.threat = threat;
  return villain;
}

bool dom_hero_invariant(const Hero *hero) {
  return hero->energy >= 0 && hero->energy <= hero->energy_max
      && hero->strikes >= 0 && hero->total_damage >= 0;
}

bool dom_villain_invariant(const Villain *villain) {
  return villain->hp >= 0 && villain->hp <= villain->hp_max;
}

bool dom_villain_defeated(const Villain *villain) {
  return villain->hp == 0;
}

int64_t dom_combo_cost(int64_t combo) {
  return 3 + combo * 2;
}

int64_t dom_raw_power(int64_t power, int64_t agility, int64_t combo) {
  return power * 100 + agility * combo * 7 + combo * combo * 3;
}

int64_t dom_armor_reduce(int64_t raw, int64_t armor) {
  return raw * (10000 - armor) / 10000;
}

int64_t dom_crit_scale(int64_t effective, int64_t combo) {
  if (combo >= CRIT_COMBO) {
    return effective * 3 / 2;
  }
  return effective;
}

int64_t dom_strike_damage(int64_t power, int64_t agility, int64_t combo, int64_t armor, int64_t hp) {
  const int64_t effective = dom_crit_scale(dom_armor_reduce(dom_raw_power(power, agility, combo), armor), combo);
  return effective < hp ? effective : hp;
}
