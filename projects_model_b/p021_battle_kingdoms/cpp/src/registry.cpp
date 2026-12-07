#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::size() const {
  return kingdoms_.size();
}

Kingdom *Registry::lookup(const string &name) {
  auto found = kingdoms_.find(name);
  return found == kingdoms_.end() ? nullptr : &found->second;
}

const Kingdom *Registry::lookup(const string &name) const {
  auto found = kingdoms_.find(name);
  return found == kingdoms_.end() ? nullptr : &found->second;
}

bool Registry::insert(const Kingdom &kingdom) {
  if (kingdoms_.count(kingdom.name) != 0) {
    return false;
  }
  kingdoms_[kingdom.name] = kingdom;
  return true;
}

vector<string> Registry::names() const {
  vector<string> ordered;
  for (const auto &entry : kingdoms_) {
    ordered.push_back(entry.first);
  }
  sort(ordered.begin(), ordered.end());
  return ordered;
}

vector<Kingdom> Registry::all() const {
  vector<Kingdom> ordered;
  for (const string &name : names()) {
    ordered.push_back(kingdoms_.at(name));
  }
  return ordered;
}

Totals Registry::tally() const {
  Totals totals;
  for (const auto &entry : kingdoms_) {
    const Kingdom &kingdom = entry.second;
    totals.kingdoms += 1;
    if (kingdom.status == "ACTIVE") {
      totals.active += 1;
    } else if (kingdom.status == "FALLEN") {
      totals.fallen += 1;
    }
    totals.gold += kingdom.gold;
    totals.wood += kingdom.wood;
    totals.stone += kingdom.stone;
    totals.troops += kingdom.total_troops();
    totals.power += kingdom.power();
    totals.raids_won += kingdom.raids_won;
    totals.raids_lost += kingdom.raids_lost;
  }
  return totals;
}

Snapshot Registry::snapshot() const {
  Snapshot frozen;
  frozen.tick = tick;
  frozen.kingdoms = kingdoms_;
  return frozen;
}

void Registry::restore(const Snapshot &snapshot) {
  tick = snapshot.tick;
  kingdoms_ = snapshot.kingdoms;
}
