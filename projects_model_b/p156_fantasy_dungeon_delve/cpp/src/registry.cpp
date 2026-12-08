#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::exists(const string &ident) const {
  return items_.find(ident) != items_.end();
}

Dungeon *Registry::find(const string &ident) {
  auto it = items_.find(ident);
  if (it == items_.end()) {
    return nullptr;
  }
  return &it->second;
}

const Dungeon *Registry::find(const string &ident) const {
  auto it = items_.find(ident);
  if (it == items_.end()) {
    return nullptr;
  }
  return &it->second;
}

bool Registry::add(const string &ident, int depth, i64 gold) {
  if (exists(ident)) {
    return false;
  }
  items_.emplace(ident, Dungeon(ident, depth, gold));
  order_.push_back(ident);
  return true;
}

i64 Registry::count() const {
  return static_cast<i64>(items_.size());
}

vector<const Dungeon *> Registry::all() const {
  vector<const Dungeon *> out;
  for (size_t index = 0; index < order_.size(); ++index) {
    const Dungeon *item = find(order_[index]);
    if (item != nullptr) {
      out.push_back(item);
    }
  }
  return out;
}

i64 Registry::sumRuns() const {
  i64 total = 0;
  for (const auto &pair : items_) {
    total += pair.second.runs;
  }
  return total;
}

i64 Registry::sumCleared() const {
  i64 total = 0;
  for (const auto &pair : items_) {
    total += pair.second.totalCleared;
  }
  return total;
}

const Dungeon *Registry::leader() const {
  const Dungeon *best = nullptr;
  i64 bestScore = 0;
  for (const Dungeon *item : all()) {
    if (item->runs == 0) {
      continue;
    }
    if (best == nullptr) {
      best = item;
      bestScore = item->lastScore;
    } else if (item->lastScore > bestScore) {
      best = item;
      bestScore = item->lastScore;
    } else if (item->lastScore == bestScore && item->ident < best->ident) {
      best = item;
      bestScore = item->lastScore;
    }
  }
  return best;
}

vector<const Dungeon *> Registry::scored() const {
  vector<const Dungeon *> out;
  for (const Dungeon *item : all()) {
    if (item->runs > 0) {
      out.push_back(item);
    }
  }
  return out;
}

}  // namespace engine
