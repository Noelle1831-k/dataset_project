#include "app.h"

static const int COLOR_POWER[6] = {5, 0, 0, 0, 9, 0};
static const int COLOR_AGILITY[6] = {0, 5, 0, 0, 0, 7};
static const int COLOR_CHARM[6] = {0, 0, 5, 7, 0, 0};
static const int PATTERN_MULT[4] = {100, 110, 120, 130};
static const int PATTERN_CHARM[4] = {0, 3, 5, 8};

static const char *TIER_NAMES[4] = {"common", "rare", "epic", "legendary"};
static const char *COLOR_NAMES[6] = {"red", "blue", "green", "violet", "gold", "silver"};
static const char *PATTERN_NAMES[4] = {"plain", "striped", "spotted", "swirl"};

int tier_of(int total) {
  if (total >= 400) {
    return 3;
  } else if (total >= 280) {
    return 2;
  } else if (total >= 180) {
    return 1;
  }
  return 0;
}

void derive(Creature *creature) {
  int head = creature->quality[0];
  int body = creature->quality[1];
  int wings = creature->quality[2];
  int tail = creature->quality[3];
  int ci = creature->color;
  int pi = creature->pattern;
  int base = 2 * head + 3 * body + 2 * wings + tail;
  creature->cost = base * PATTERN_MULT[pi] / 100;
  creature->power = 2 * head + body + wings + COLOR_POWER[ci];
  creature->agility = head + 2 * wings + tail + COLOR_AGILITY[ci];
  creature->charm = body + 2 * tail + wings + COLOR_CHARM[ci] + PATTERN_CHARM[pi];
  creature->total = creature->power + creature->agility + creature->charm;
}

void rewrite_quality(Creature *creature, int slot, int quality) {
  creature->quality[slot] = quality;
  derive(creature);
}

static int cmp_int(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

int median_cost(Creature *creatures, int count) {
  int costs[MAX_ITEMS];
  if (count == 0) {
    return 0;
  }
  for (int i = 0; i < count; ++i) {
    costs[i] = creatures[i].cost;
  }
  qsort(costs, (size_t)count, sizeof(int), cmp_int);
  return costs[(count - 1) / 2];
}

void cmd_stats(World *world, const TokenList *toks) {
  Creature sorted[MAX_ITEMS];
  int tiers[4] = {0, 0, 0, 0};
  int colors[6] = {0, 0, 0, 0, 0, 0};
  int patterns[4] = {0, 0, 0, 0};
  int mean_cost = 0;
  int mean_power = 0;
  int median = 0;
  int min_power = 0;
  int max_power = 0;
  if (toks->count != 1) {
    printf("ERR ARGS\n");
    return;
  }
  int n = world_snapshot(world, sorted);
  if (n > 0) {
    int power_sum = 0;
    mean_cost = world->total_cost / n;
    min_power = sorted[0].power;
    max_power = sorted[0].power;
    for (int i = 0; i < n; ++i) {
      power_sum += sorted[i].power;
      if (sorted[i].power < min_power) {
        min_power = sorted[i].power;
      }
      if (sorted[i].power > max_power) {
        max_power = sorted[i].power;
      }
      tiers[tier_of(sorted[i].total)] += 1;
      colors[sorted[i].color] += 1;
      patterns[sorted[i].pattern] += 1;
    }
    mean_power = power_sum / n;
    median = median_cost(sorted, n);
  }
  printf("STATS count=%d cost=%d free=%d\n", n, world->total_cost,
         world_free_budget(world));
  printf("MEAN cost=%d power=%d\n", mean_cost, mean_power);
  printf("MEDIAN cost=%d\n", median);
  printf("RANGE power %d %d\n", min_power, max_power);
  printf("TIERS %s=%d %s=%d %s=%d %s=%d\n", TIER_NAMES[0], tiers[0],
         TIER_NAMES[1], tiers[1], TIER_NAMES[2], tiers[2],
         TIER_NAMES[3], tiers[3]);
  printf("COLORS %s=%d %s=%d %s=%d %s=%d %s=%d %s=%d\n", COLOR_NAMES[0],
         colors[0], COLOR_NAMES[1], colors[1], COLOR_NAMES[2], colors[2],
         COLOR_NAMES[3], colors[3], COLOR_NAMES[4], colors[4], COLOR_NAMES[5],
         colors[5]);
  printf("PATTERNS %s=%d %s=%d %s=%d %s=%d\n", PATTERN_NAMES[0],
         patterns[0], PATTERN_NAMES[1], patterns[1], PATTERN_NAMES[2],
         patterns[2], PATTERN_NAMES[3], patterns[3]);
}
