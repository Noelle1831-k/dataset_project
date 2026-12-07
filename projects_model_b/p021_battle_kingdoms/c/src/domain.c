#include "common.h"

Kingdom dom_make(const char *name, int64_t gold, int64_t wood, int64_t stone) {
  Kingdom kingdom;
  memset(&kingdom, 0, sizeof(kingdom));
  snprintf(kingdom.name, sizeof(kingdom.name), "%s", name);
  kingdom.gold = gold;
  kingdom.wood = wood;
  kingdom.stone = stone;
  snprintf(kingdom.status, sizeof(kingdom.status), "ACTIVE");
  return kingdom;
}

int64_t dom_troops(const Kingdom *k) {
  return k->spear + k->archer + k->knight;
}

int64_t dom_power(const Kingdom *k) {
  int64_t score = 10 * k->farms + 15 * k->mines + 20 * k->barracks + 25 * k->walls;
  score += 12 * k->spear + 18 * k->archer + 30 * k->knight;
  score += k->gold / 100 + k->wood / 100 + k->stone / 100;
  return score;
}

int64_t dom_attack(const Kingdom *k) {
  return 12 * k->spear + 18 * k->archer + 30 * k->knight + 20 * k->barracks;
}

int64_t dom_defense(const Kingdom *k) {
  return 10 * k->spear + 24 * k->archer + 34 * k->knight + 25 * k->walls + 15 * k->barracks;
}

void dom_losses(Kingdom *k, int64_t basis_points) {
  k->spear -= k->spear * basis_points / 10000;
  k->archer -= k->archer * basis_points / 10000;
  k->knight -= k->knight * basis_points / 10000;
}

static void cost_of(const char *table, const char *key, int64_t count,
                    int64_t *gold, int64_t *wood, int64_t *stone) {
  int64_t values[3] = {0, 0, 0};
  const char *entry = table;
  while (entry != NULL && *entry != '\0') {
    const char *equals = strchr(entry, '=');
    if (equals == NULL) {
      break;
    }
    size_t width = (size_t)(equals - entry);
    if (strlen(key) == width && strncmp(entry, key, width) == 0) {
      sscanf(equals + 1, "%" SCNd64 "/%" SCNd64 "/%" SCNd64,
             &values[0], &values[1], &values[2]);
      break;
    }
    entry = strchr(entry, '|');
    if (entry != NULL) {
      entry++;
    }
  }
  *gold = values[0] * count;
  *wood = values[1] * count;
  *stone = values[2] * count;
}

void dom_build_cost(const char *kind, int64_t count, int64_t *gold, int64_t *wood, int64_t *stone) {
  const char *table = "FARM=50/30/0|MINE=80/50/20|BARRACKS=120/80/40|WALL=100/40/90";
  cost_of(table, kind, count, gold, wood, stone);
}

void dom_recruit_cost(const char *unit, int64_t count, int64_t *gold, int64_t *wood, int64_t *stone) {
  const char *table = "SPEAR=20/10/0|ARCHER=35/25/0|KNIGHT=60/20/15";
  cost_of(table, unit, count, gold, wood, stone);
}

int64_t dom_scaled(int64_t base, int64_t basis_points) {
  return base * basis_points / 10000;
}
