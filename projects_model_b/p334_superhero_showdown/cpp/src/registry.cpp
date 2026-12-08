#include "common.hpp"

namespace engine {

void reg_addHero(Registry& registry, const Hero& hero) {
  registry.heroes[hero.hid] = hero;
  registry.heroOrder.push_back(hero.hid);
}

void reg_addVillain(Registry& registry, const Villain& villain) {
  registry.villains[villain.vid] = villain;
  registry.villainOrder.push_back(villain.vid);
}

Hero* reg_findHero(Registry& registry, const std::string& hid) {
  const auto it = registry.heroes.find(hid);
  return it == registry.heroes.end() ? nullptr : &it->second;
}

const Hero* reg_findHero(const Registry& registry, const std::string& hid) {
  const auto it = registry.heroes.find(hid);
  return it == registry.heroes.end() ? nullptr : &it->second;
}

Villain* reg_findVillain(Registry& registry, const std::string& vid) {
  const auto it = registry.villains.find(vid);
  return it == registry.villains.end() ? nullptr : &it->second;
}

const Villain* reg_findVillain(const Registry& registry, const std::string& vid) {
  const auto it = registry.villains.find(vid);
  return it == registry.villains.end() ? nullptr : &it->second;
}

i64 reg_heroCount(const Registry& registry) {
  return static_cast<i64>(registry.heroOrder.size());
}

i64 reg_villainCount(const Registry& registry) {
  return static_cast<i64>(registry.villainOrder.size());
}

std::vector<const Hero*> reg_allHeroes(const Registry& registry) {
  std::vector<const Hero*> heroes;
  for (std::size_t i = 0; i < registry.heroOrder.size(); ++i) {
    const auto it = registry.heroes.find(registry.heroOrder[i]);
    if (it != registry.heroes.end()) {
      heroes.push_back(&it->second);
    }
  }
  return heroes;
}

std::vector<const Villain*> reg_allVillains(const Registry& registry) {
  std::vector<const Villain*> villains;
  for (std::size_t i = 0; i < registry.villainOrder.size(); ++i) {
    const auto it = registry.villains.find(registry.villainOrder[i]);
    if (it != registry.villains.end()) {
      villains.push_back(&it->second);
    }
  }
  return villains;
}

i64 reg_defeatedCount(const Registry& registry) {
  i64 total = 0;
  const std::vector<const Villain*> villains = reg_allVillains(registry);
  for (std::size_t i = 0; i < villains.size(); ++i) {
    if (dom_villainDefeated(*villains[i])) {
      total += 1;
    }
  }
  return total;
}

}  // namespace engine
