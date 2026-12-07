#include "common.hpp"

namespace engine {
using namespace std;

void Registry::add(const Structure &st) {
  items_[st.id] = st;
}

bool Registry::has(const string &id) const {
  return items_.count(id) > 0;
}

const Structure &Registry::get(const string &id) const {
  auto it = items_.find(id);
  if (it == items_.end()) {
    throw CommandError("NOT_FOUND");
  }
  return it->second;
}

Structure &Registry::getMut(const string &id) {
  auto it = items_.find(id);
  if (it == items_.end()) {
    throw CommandError("NOT_FOUND");
  }
  return it->second;
}

void Registry::remove(const string &id) {
  auto it = items_.find(id);
  if (it == items_.end()) {
    throw CommandError("NOT_FOUND");
  }
  items_.erase(it);
}

vector<string> Registry::ids() const {
  vector<string> out;
  for (const auto &entry : items_) {
    out.push_back(entry.first);
  }
  return out;
}

vector<Structure> Registry::all() const {
  vector<Structure> out;
  for (const auto &entry : items_) {
    out.push_back(entry.second);
  }
  return out;
}

size_t Registry::count() const {
  return items_.size();
}

int Registry::levels(const string &type) const {
  int total = 0;
  for (const auto &entry : items_) {
    if (entry.second.type == type) {
      total += entry.second.level;
    }
  }
  return total;
}

int Registry::typeCount(const string &type) const {
  int total = 0;
  for (const auto &entry : items_) {
    if (entry.second.type == type) {
      total += 1;
    }
  }
  return total;
}

void Registry::replace(const vector<Structure> &items) {
  items_.clear();
  for (const Structure &st : items) {
    items_[st.id] = st;
  }
}

}  // namespace engine
