#include "common.hpp"

using namespace std;

namespace engine {

void Registry::add(const Character &hero) {
  if (items.count(hero.cid) > 0) {
    throw Fault{"DUPLICATE"};
  }
  items[hero.cid] = hero;
  mutations += 1;
}

Character &Registry::get(const std::string &cid) {
  auto it = items.find(cid);
  if (it == items.end()) {
    throw Fault{"NOT_FOUND"};
  }
  return it->second;
}

void Registry::note_mutation() {
  mutations += 1;
}

size_t Registry::size() const {
  return items.size();
}

vector<const Character *> Registry::ordered() const {
  vector<const Character *> rows;
  for (const auto &entry : items) {
    rows.push_back(&entry.second);
  }
  return rows;
}

vector<string> Registry::roles_present() const {
  vector<string> names;
  for (const auto &entry : items) {
    bool seen = false;
    for (const string &name : names) {
      if (name == entry.second.role) {
        seen = true;
        break;
      }
    }
    if (!seen) {
      names.push_back(entry.second.role);
    }
  }
  sort(names.begin(), names.end());
  return names;
}

vector<const Character *> Registry::members_of(const std::string &role) const {
  vector<const Character *> rows;
  for (const auto &entry : items) {
    if (entry.second.role == role) {
      rows.push_back(&entry.second);
    }
  }
  return rows;
}

} // namespace engine
