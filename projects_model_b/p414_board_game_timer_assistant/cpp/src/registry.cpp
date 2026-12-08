#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::reg_add(Registry &registry, const Timer &timer) {
  if (registry.index.find(timer.ident) != registry.index.end()) {
    return false;
  }
  registry.index.emplace(timer.ident, timer);
  return true;
}

Timer *engine::reg_get(Registry &registry, const string &ident) {
  auto found = registry.index.find(ident);
  if (found == registry.index.end()) {
    return nullptr;
  }
  return &found->second;
}

void engine::reg_restore(Registry &registry, const string &ident, bool present,
                         const Timer &before) {
  if (!present) {
    registry.index.erase(ident);
    return;
  }
  registry.index[ident] = before;
}

size_t engine::reg_size(const Registry &registry) {
  return registry.index.size();
}

vector<Timer> engine::reg_all(const Registry &registry) {
  vector<Timer> items;
  for (const auto &entry : registry.index) {
    items.push_back(entry.second);
  }
  return items;
}
