#include "common.h"

char dom_sector(const char *raw, bool *ok) {
  *ok = strlen(raw) == 1;
  if (!*ok) return ' ';
  char ch = (char)toupper((unsigned char)raw[0]);
  *ok = ch >= 'A' && ch <= 'Z';
  return *ok ? ch : ' ';
}

bool dom_valid_type(const char *type) {
  return strcmp(type, "drone") == 0 || strcmp(type, "brute") == 0 || strcmp(type, "boss") == 0;
}

bool dom_valid_weapon(const char *weapon) {
  return strcmp(weapon, "rifle") == 0 || strcmp(weapon, "plasma") == 0
    || strcmp(weapon, "emp") == 0;
}

Alien dom_build(int id, char sector, const char *type, int64_t power, int difficulty) {
  int hp_factor = 3, diff_factor = 10, score_factor = 2, bonus = 5;
  if (strcmp(type, "brute") == 0) { hp_factor = 5; diff_factor = 18; score_factor = 3; bonus = 10; }
  if (strcmp(type, "boss") == 0) { hp_factor = 8; diff_factor = 30; score_factor = 5; bonus = 20; }
  Alien alien;
  memset(&alien, 0, sizeof(alien));
  alien.id = id; alien.sector = sector;
  snprintf(alien.type, sizeof(alien.type), "%s", type);
  alien.power = power;
  alien.max_hp = power * hp_factor + (int64_t)difficulty * diff_factor;
  alien.hp = alien.max_hp;
  alien.reward = power * score_factor + bonus;
  snprintf(alien.status, sizeof(alien.status), "active");
  return alien;
}

int64_t dom_damage(const char *type, const char *weapon, int difficulty) {
  int64_t base = 30, per_level = 5;
  if (strcmp(weapon, "plasma") == 0) { base = 55; per_level = 8; }
  if (strcmp(weapon, "emp") == 0) { base = 45; per_level = 6; }
  int64_t raw = base + per_level * difficulty;
  if (strcmp(type, "boss") == 0) raw -= 15;
  return raw < 5 ? 5 : raw;
}

const char *dom_threat(int64_t total_power) {
  if (total_power <= 500) return "LOW";
  if (total_power <= 1500) return "GUARDED";
  if (total_power <= 4000) return "ELEVATED";
  return "CRITICAL";
}
