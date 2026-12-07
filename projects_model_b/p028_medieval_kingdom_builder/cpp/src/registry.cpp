#include "common.hpp"

using namespace std;

namespace engine {

Registry::Registry(Kingdom& realm) : realm_(realm) {}

i64 Registry::count() const {
  return static_cast<i64>(realm_.structures.size());
}

bool Registry::full() const {
  return count() >= static_cast<i64>(MAX_STRUCTURES);
}

Structure* Registry::add(int kind) {
  if (full()) {
    return nullptr;
  }
  Structure item;
  item.sid = realm_.next_id;
  item.kind = kind;
  item.level = 1;
  realm_.next_id += 1;
  realm_.structures.push_back(item);
  return &realm_.structures.back();
}

Structure* Registry::find(i64 sid) {
  for (size_t index = 0; index < realm_.structures.size(); ++index) {
    if (realm_.structures[index].sid == sid) {
      return &realm_.structures[index];
    }
  }
  return nullptr;
}

i64 Registry::level_sum(int kind) const {
  i64 total = 0;
  for (size_t index = 0; index < realm_.structures.size(); ++index) {
    if (realm_.structures[index].kind == kind) {
      total += realm_.structures[index].level;
    }
  }
  return total;
}

bool Registry::affordable(const Cost& cost) const {
  return realm_.gold >= cost.gold && realm_.wood >= cost.wood && realm_.stone >= cost.stone;
}

void Registry::pay(const Cost& cost) {
  realm_.gold -= cost.gold;
  realm_.wood -= cost.wood;
  realm_.stone -= cost.stone;
}

}  // namespace engine
