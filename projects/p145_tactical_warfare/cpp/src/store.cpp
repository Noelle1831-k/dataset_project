#include "app.hpp"

#include <algorithm>

Unit::Unit()
    : uid(""), side(0), kind(0), x(0), y(0), hp(0), atk(0), mov(0), active(0) {
}

Unit::Unit(const std::string &id, int sd, int kd, int ux, int uy,
           int h, int a, int m)
    : uid(id), side(sd), kind(kd), x(ux), y(uy), hp(h), atk(a), mov(m),
      active(0) {
}

int Unit::score() const {
  int base = hp * 10 + atk * 3 + mov * 2;
  if (active != 0) {
    base += 5;
  }
  return base;
}

Battlefield::Battlefield() {
  reset(0, 0, 0, false);
}

void Battlefield::reset(int w, int h, int cap, bool init) {
  width = w;
  height = h;
  capacity = cap;
  units.clear();
  tick = 0;
  kills = 0;
  initialized = init;
}

int Battlefield::size() const {
  return static_cast<int>(units.size());
}

Unit *Battlefield::get(const std::string &uid) {
  for (std::size_t i = 0; i < units.size(); i += 1) {
    if (units[i].uid == uid) {
      return &units[i];
    }
  }
  return nullptr;
}

bool Battlefield::exists(const std::string &uid) const {
  for (std::size_t i = 0; i < units.size(); i += 1) {
    if (units[i].uid == uid) {
      return true;
    }
  }
  return false;
}

void Battlefield::add(const Unit &unit) {
  units.push_back(unit);
}

bool Battlefield::remove(const std::string &uid) {
  for (std::size_t i = 0; i < units.size(); i += 1) {
    if (units[i].uid == uid) {
      units.erase(units.begin() + static_cast<long>(i));
      return true;
    }
  }
  return false;
}

void Battlefield::restore(const Unit &snap) {
  if (!exists(snap.uid)) {
    units.push_back(snap);
    return;
  }
  Unit *unit = get(snap.uid);
  if (unit != nullptr) {
    *unit = snap;
  }
}

Unit *Battlefield::occupants(int x, int y) {
  for (std::size_t i = 0; i < units.size(); i += 1) {
    if (units[i].x == x && units[i].y == y) {
      return &units[i];
    }
  }
  return nullptr;
}

std::vector<Unit> Battlefield::live() const {
  std::vector<Unit> out;
  for (std::size_t i = 0; i < units.size(); i += 1) {
    out.push_back(units[i]);
  }
  return out;
}
