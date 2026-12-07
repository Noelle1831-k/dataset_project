#include "common.hpp"

using namespace std;

namespace engine {

const char* const TYPE_NAMES[5] = {"castle", "farm", "market", "barracks", "wall"};
const i64 COST_GOLD[5] = {200, 50, 120, 100, 0};
const i64 COST_WOOD[5] = {50, 40, 60, 30, 30};
const i64 COST_STONE[5] = {150, 0, 0, 60, 80};
const i64 SCORE_PER_LEVEL[5] = {120, 30, 45, 50, 25};
const i64 DEFENSE_PER_LEVEL[5] = {40, 0, 0, 15, 25};
const char* const STANCE_NAMES[3] = {"neutral", "war", "ally"};

i64 Kingdom::defense() const {
  i64 total = 0;
  for (size_t index = 0; index < structures.size(); ++index) {
    total += DEFENSE_PER_LEVEL[structures[index].kind] * structures[index].level;
  }
  return total;
}

i64 Kingdom::score() const {
  i64 base = 0;
  for (size_t index = 0; index < structures.size(); ++index) {
    base += SCORE_PER_LEVEL[structures[index].kind] * structures[index].level;
  }
  i64 total = base + 15 * wins - 10 * losses;
  return total > 0 ? total : 0;
}

i64 clamp_i64(i64 value, i64 low, i64 high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

Cost build_cost(int kind) {
  Cost cost;
  cost.gold = COST_GOLD[kind];
  cost.wood = COST_WOOD[kind];
  cost.stone = COST_STONE[kind];
  return cost;
}

Cost upgrade_cost(int kind, i64 level) {
  Cost cost;
  cost.gold = (COST_GOLD[kind] / 2 + 20) * level;
  cost.wood = (COST_WOOD[kind] / 2 + 10) * level;
  cost.stone = (COST_STONE[kind] / 2 + 10) * level;
  return cost;
}

i64 faction_hash(const string& name) {
  i64 total = 0;
  for (size_t index = 0; index < name.size(); ++index) {
    total += static_cast<i64>(index + 1) * static_cast<i64>(name[index]);
  }
  return total;
}

bool type_index(const string& name, int& out) {
  for (int kind = 0; kind < 5; ++kind) {
    if (name == TYPE_NAMES[kind]) {
      out = kind;
      return true;
    }
  }
  return false;
}

bool stance_index(const string& name, int& out) {
  for (int stance = 0; stance < 3; ++stance) {
    if (name == STANCE_NAMES[stance]) {
      out = stance;
      return true;
    }
  }
  return false;
}

const char* kind_name(int kind) {
  if (kind < 0 || kind >= 5) {
    return "unknown";
  }
  return TYPE_NAMES[kind];
}

const char* stance_name(int value) {
  if (value < 0 || value >= 3) {
    return "neutral";
  }
  return STANCE_NAMES[value];
}

i64 ally_count(const StanceMap& treaties) {
  i64 total = 0;
  for (StanceMap::const_iterator it = treaties.begin(); it != treaties.end(); ++it) {
    if (it->second == static_cast<int>(Stance::Ally)) {
      ++total;
    }
  }
  return total;
}

}  // namespace engine
