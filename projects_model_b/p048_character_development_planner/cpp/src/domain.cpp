#include "common.hpp"

namespace engine {

namespace {

struct Weights {
  const char *name;
  i64 attr_pct;
  i64 skill_pct;
};

const Weights ROLE_TABLE[] = {
    {"warrior", 70, 30}, {"mage", 30, 70}, {"rogue", 40, 60},
    {"cleric", 35, 65},  {"ranger", 55, 45},
};

const Weights PATH_TABLE[] = {
    {"bulwark", 70, 30}, {"arcana", 25, 75}, {"hybrid", 50, 50},
};

bool lookup_weights(const Weights *table, size_t count, const std::string &name,
                    i64 &attr_pct, i64 &skill_pct) {
  for (size_t index = 0; index < count; ++index) {
    if (name == table[index].name) {
      attr_pct = table[index].attr_pct;
      skill_pct = table[index].skill_pct;
      return true;
    }
  }
  return false;
}

} // namespace

std::vector<std::string> role_names() {
  std::vector<std::string> names;
  for (const Weights &entry : ROLE_TABLE) {
    names.push_back(entry.name);
  }
  return names;
}

std::vector<std::string> path_names() {
  std::vector<std::string> names;
  for (const Weights &entry : PATH_TABLE) {
    names.push_back(entry.name);
  }
  return names;
}

bool role_weights(const std::string &role, i64 &attr_pct, i64 &skill_pct) {
  const size_t count = sizeof(ROLE_TABLE) / sizeof(ROLE_TABLE[0]);
  return lookup_weights(ROLE_TABLE, count, role, attr_pct, skill_pct);
}

bool path_weights(const std::string &path, i64 &attr_pct, i64 &skill_pct) {
  const size_t count = sizeof(PATH_TABLE) / sizeof(PATH_TABLE[0]);
  return lookup_weights(PATH_TABLE, count, path, attr_pct, skill_pct);
}

i64 base_pool(i64 level) {
  return POOL_BASE + level * POOL_PER_LVL;
}

i64 power_of(const std::string &role, i64 attr, i64 skill, i64 lvl, i64 xp) {
  i64 attr_pct = 0;
  i64 skill_pct = 0;
  if (!role_weights(role, attr_pct, skill_pct)) {
    return 0;
  }
  i64 weighted = (attr * attr_pct + skill * skill_pct) / 100;
  return weighted + lvl * 5 + xp / 100;
}

std::string tier_of(i64 power) {
  if (power >= 150) {
    return "legend";
  }
  if (power >= 100) {
    return "elite";
  }
  if (power >= 60) {
    return "veteran";
  }
  if (power >= 30) {
    return "journeyman";
  }
  return "novice";
}

i64 Character::power() const {
  return power_of(role, attr, skill, lvl, xp);
}

std::string Character::tier() const {
  return tier_of(power());
}

Snapshot Character::snapshot() const {
  return Snapshot{attr, skill, pool};
}

void Character::restore(const Snapshot &snap) {
  attr = snap.attr;
  skill = snap.skill;
  pool = snap.pool;
}

} // namespace engine
