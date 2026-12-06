#include "app.hpp"

Scale::Scale() : root(0), plays(0), rev(1) {}

Scale::Scale(const std::string &sid, const std::string &label, int rootPc,
             const std::vector<int> &steps)
    : id(sid), name(label), root(rootPc), degrees(steps), plays(0), rev(1) {}

int Scale::span() const {
  if (degrees.empty()) {
    return 0;
  }
  int last = degrees[degrees.size() - 1];
  int first = degrees[0];
  return last - first;
}

int Scale::degreeCount() const {
  return static_cast<int>(degrees.size());
}

int Scale::noteAt(int index) const {
  int slot = index % static_cast<int>(degrees.size());
  int base = root + degrees[slot];
  return base % 12;
}

Record::Record() : kind(-1), id(""), delta(0), hasSnapshot(false) {}

Outcome::Outcome() : ok(false), text(""), record() {}

Store::Store() : slots() {}

std::size_t Store::count() const { return slots.size(); }

bool Store::isFull() const { return slots.size() >= 64; }

int Store::findIndex(const std::string &sid) const {
  for (std::size_t i = 0; i < slots.size(); i += 1) {
    if (slots[i].id == sid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

Scale *Store::get(const std::string &sid) {
  int idx = findIndex(sid);
  if (idx < 0) {
    return NULL;
  }
  return &slots[static_cast<std::size_t>(idx)];
}

const Scale *Store::peek(const std::string &sid) const {
  int idx = findIndex(sid);
  if (idx < 0) {
    return NULL;
  }
  return &slots[static_cast<std::size_t>(idx)];
}

bool Store::insert(const Scale &scale) {
  if (isFull()) {
    return false;
  }
  slots.push_back(scale);
  return true;
}

bool Store::remove(const std::string &sid, Scale &gone) {
  int idx = findIndex(sid);
  if (idx < 0) {
    return false;
  }
  gone = slots[static_cast<std::size_t>(idx)];
  slots.erase(slots.begin() + idx);
  return true;
}

bool Store::restore(const Scale &scale) {
  if (isFull()) {
    return false;
  }
  slots.push_back(scale);
  return true;
}
