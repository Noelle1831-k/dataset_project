#include "common.hpp"

namespace engine {

static bool srch_matches(const Hero& hero, i64 minDamage) {
  return hero.totalDamage >= minDamage;
}

std::vector<const Hero*> srch_topHeroes(Registry& registry, i64 limit, i64 minDamage) {
  std::vector<const Hero*> selected;
  const std::vector<const Hero*> heroes = reg_allHeroes(registry);
  for (std::size_t i = 0; i < heroes.size(); ++i) {
    if (srch_matches(*heroes[i], minDamage)) {
      selected.push_back(heroes[i]);
    }
  }
  std::sort(selected.begin(), selected.end(), [](const Hero* left, const Hero* right) {
    if (left->totalDamage != right->totalDamage) {
      return left->totalDamage > right->totalDamage;
    }
    if (left->power != right->power) {
      return left->power > right->power;
    }
    return left->hid < right->hid;
  });
  if (static_cast<i64>(selected.size()) > limit) {
    selected.resize(static_cast<std::size_t>(limit));
  }
  return selected;
}

}  // namespace engine
