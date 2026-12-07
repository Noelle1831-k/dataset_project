#include "common.hpp"

namespace engine {

i64 pct_hp(const Ninja &ninja) {
  return ninja.hp * 100 / ninja.max_hp;
}

i64 score_of(const Ninja &ninja) {
  return ninja.atk * 3 + ninja.dfn * 2 + ninja.spd * 2 + ninja.hp / 10 + ninja.wins * 50;
}

bool style_beats(const std::string &attacker, const std::string &defender) {
  if (attacker == "blade" && defender == "chain") {
    return true;
  }
  if (attacker == "chain" && defender == "shuriken") {
    return true;
  }
  return attacker == "shuriken" && defender == "blade";
}

bool valid_ninja(const Ninja &ninja) {
  if (ninja.hp < 1 || ninja.hp > 9999) return false;
  if (ninja.atk < 1 || ninja.atk > 999) return false;
  if (ninja.dfn < 0 || ninja.dfn > 999) return false;
  if (ninja.spd < 0 || ninja.spd > 999) return false;
  return ninja.style == "blade" || ninja.style == "shuriken" || ninja.style == "chain";
}

}  // namespace engine
