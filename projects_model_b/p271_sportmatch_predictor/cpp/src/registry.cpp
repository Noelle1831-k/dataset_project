#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::addMatch(const Match &match) {
  if (index.find(match.mid) != index.end()) {
    return false;
  }
  index[match.mid] = items.size();
  items.push_back(match);
  return true;
}

Match *Registry::find(const string &mid) {
  auto slot = index.find(mid);
  if (slot == index.end()) {
    return nullptr;
  }
  return &items[slot->second];
}

const Match *Registry::find(const string &mid) const {
  auto slot = index.find(mid);
  if (slot == index.end()) {
    return nullptr;
  }
  return &items[slot->second];
}

size_t Registry::size() const {
  return items.size();
}

const vector<Match> &Registry::all() const {
  return items;
}

Counts Registry::counts() const {
  Counts summary;
  for (const Match &match : items) {
    if (match.status == Status::Pending) {
      ++summary.pending;
    } else if (match.status == Status::Predicted) {
      ++summary.predicted;
    } else {
      ++summary.resolved;
    }
  }
  return summary;
}

vector<string> Registry::sports() const {
  vector<string> present;
  for (const Match &match : items) {
    bool seen = false;
    for (const string &sport : present) {
      if (sport == match.sport) {
        seen = true;
        break;
      }
    }
    if (!seen) {
      present.push_back(match.sport);
    }
  }
  sort(present.begin(), present.end());
  return present;
}

Registry Registry::snapshot() const {
  Registry frozen;
  frozen.items = items;
  frozen.index = index;
  return frozen;
}

size_t Registry::restore(const Registry &frozen) {
  items = frozen.items;
  index = frozen.index;
  return items.size();
}

}  // namespace engine
