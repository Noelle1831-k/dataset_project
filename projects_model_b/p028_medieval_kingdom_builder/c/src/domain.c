#include "common.h"

const char *const TYPE_NAMES[5] = {"castle", "farm", "market", "barracks", "wall"};
const int64_t COST_GOLD[5] = {200, 50, 120, 100, 0};
const int64_t COST_WOOD[5] = {50, 40, 60, 30, 30};
const int64_t COST_STONE[5] = {150, 0, 0, 60, 80};
const int64_t SCORE_PER_LEVEL[5] = {120, 30, 45, 50, 25};
const int64_t DEFENSE_PER_LEVEL[5] = {40, 0, 0, 15, 25};
const char *const STANCE_NAMES[3] = {"neutral", "war", "ally"};

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

Cost dom_build_cost(int kind) {
  Cost cost;
  cost.gold = COST_GOLD[kind];
  cost.wood = COST_WOOD[kind];
  cost.stone = COST_STONE[kind];
  return cost;
}

Cost dom_upgrade_cost(int kind, int64_t level) {
  Cost cost;
  cost.gold = (COST_GOLD[kind] / 2 + 20) * level;
  cost.wood = (COST_WOOD[kind] / 2 + 10) * level;
  cost.stone = (COST_STONE[kind] / 2 + 10) * level;
  return cost;
}

int64_t dom_faction_hash(const char *name) {
  int64_t total = 0;
  size_t index = 0;
  for (index = 0; name[index] != '\0'; ++index) {
    total += (int64_t)(index + 1) * (int64_t)name[index];
  }
  return total;
}

int dom_type_index(const char *name) {
  int kind = 0;
  for (kind = 0; kind < 5; ++kind) {
    if (strcmp(name, TYPE_NAMES[kind]) == 0) {
      return kind;
    }
  }
  return -1;
}

bool dom_stance_index(const char *name, int *out) {
  int stance = 0;
  for (stance = 0; stance < 3; ++stance) {
    if (strcmp(name, STANCE_NAMES[stance]) == 0) {
      *out = stance;
      return true;
    }
  }
  return false;
}

const char *dom_kind_name(int kind) {
  if (kind < 0 || kind >= 5) {
    return "unknown";
  }
  return TYPE_NAMES[kind];
}

const char *dom_stance_name(int stance) {
  if (stance < 0 || stance >= 3) {
    return "neutral";
  }
  return STANCE_NAMES[stance];
}

int64_t dom_defense(const Kingdom *realm) {
  int64_t total = 0;
  int index = 0;
  for (index = 0; index < realm->nstruct; ++index) {
    total += DEFENSE_PER_LEVEL[realm->structs[index].kind] * realm->structs[index].level;
  }
  return total;
}

int64_t dom_score(const Kingdom *realm) {
  int64_t base = 0;
  int64_t total = 0;
  int index = 0;
  for (index = 0; index < realm->nstruct; ++index) {
    base += SCORE_PER_LEVEL[realm->structs[index].kind] * realm->structs[index].level;
  }
  total = base + 15 * realm->wins - 10 * realm->losses;
  return total > 0 ? total : 0;
}

int64_t dom_ally_count(const Kingdom *realm) {
  int64_t total = 0;
  int index = 0;
  for (index = 0; index < realm->ntreaty; ++index) {
    if (realm->treaties[index].stance == 2) {
      total += 1;
    }
  }
  return total;
}
