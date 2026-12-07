#include "common.hpp"

namespace engine {

bool reg_add(Registry &registry, const Ninja &ninja) {
  if (static_cast<i64>(registry.ninjas.size()) >= kMaxNinjas) {
    return false;
  }
  registry.ninjas[ninja.id] = ninja;
  return true;
}

Ninja *reg_get(Registry &registry, const std::string &id) {
  auto it = registry.ninjas.find(id);
  return it == registry.ninjas.end() ? nullptr : &it->second;
}

std::vector<const Ninja *> reg_all(const Registry &registry) {
  std::vector<const Ninja *> result;
  result.reserve(registry.ninjas.size());
  for (const auto &item : registry.ninjas) {
    result.push_back(&item.second);
  }
  std::sort(result.begin(), result.end(), [](const Ninja *left, const Ninja *right) {
    return left->id < right->id;
  });
  return result;
}

Duel *reg_find_duel(Registry &registry, const std::string &id) {
  for (Duel &duel : registry.duels) {
    if (duel.a == id || duel.b == id) {
      return &duel;
    }
  }
  return nullptr;
}

void reg_close_duel(Registry &registry, const std::string &id) {
  registry.duels.erase(std::remove_if(registry.duels.begin(), registry.duels.end(),
                                      [&id](const Duel &duel) {
                                        return duel.a == id || duel.b == id;
                                      }),
                       registry.duels.end());
}

void reg_clone(const Registry &registry, std::vector<Ninja> &ninjas, std::vector<Duel> &duels) {
  ninjas.clear();
  duels.clear();
  ninjas.reserve(registry.ninjas.size());
  for (const Ninja *ninja : reg_all(registry)) {
    ninjas.push_back(*ninja);
  }
  duels = registry.duels;
}

void reg_restore(Registry &registry, const std::vector<Ninja> &ninjas, const std::vector<Duel> &duels) {
  registry.ninjas.clear();
  for (const Ninja &ninja : ninjas) {
    registry.ninjas[ninja.id] = ninja;
  }
  registry.duels = duels;
}

}  // namespace engine
