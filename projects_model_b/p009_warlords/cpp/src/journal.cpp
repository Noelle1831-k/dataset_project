#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::push(const JournalEntry& entry) {
  if (static_cast<int>(entries_.size()) >= kJournalLimit) {
    entries_.pop_front();
  }
  entries_.push_back(entry);
}

void Journal::recordRegister(i64 ident) {
  JournalEntry entry;
  entry.kind = SnapKind::Register;
  entry.ident = ident;
  push(entry);
}

void Journal::recordSingle(const Warlord& entity) {
  JournalEntry entry;
  entry.kind = SnapKind::Single;
  entry.first = entity;
  push(entry);
}

void Journal::recordPair(const Warlord& first, const Warlord& second) {
  JournalEntry entry;
  entry.kind = SnapKind::Pair;
  entry.first = first;
  entry.second = second;
  push(entry);
}

int Journal::size() const {
  return static_cast<int>(entries_.size());
}

int Journal::replay(Registry& registry, int steps) {
  for (int index = 0; index < steps; index += 1) {
    const JournalEntry entry = entries_.back();
    entries_.pop_back();
    if (entry.kind == SnapKind::Register) {
      registry.remove(entry.ident);
    } else if (entry.kind == SnapKind::Single) {
      registry.replace(entry.first);
    } else {
      registry.replace(entry.first);
      registry.replace(entry.second);
    }
  }
  return steps;
}
