#include "common.hpp"

namespace engine {
using namespace std;

Dungeon::Dungeon(const string &name, int slots, i64 reserve)
    : ident(name), depth(slots), gold(reserve), rooms(static_cast<size_t>(slots)) {}

i64 Dungeon::filledCount() const {
  i64 total = 0;
  for (size_t index = 0; index < rooms.size(); ++index) {
    if (rooms[index].filled) {
      total += 1;
    }
  }
  return total;
}

Snapshot Dungeon::snapshot() const {
  Snapshot snap;
  snap.rooms = rooms;
  snap.runs = runs;
  snap.lastScore = lastScore;
  snap.lastOutcome = lastOutcome;
  snap.totalCleared = totalCleared;
  return snap;
}

void Dungeon::restore(const Snapshot &snap) {
  rooms = snap.rooms;
  runs = snap.runs;
  lastScore = snap.lastScore;
  lastOutcome = snap.lastOutcome;
  totalCleared = snap.totalCleared;
}

bool dom_is_kind(const string &kind) {
  return kind == kTagTrap || kind == kTagPuzzle || kind == kTagMonster;
}

i64 dom_effective_threat(const Room &room) {
  if (room.kind == kTagTrap) {
    return room.threat + 10;
  }
  if (room.kind == kTagPuzzle) {
    return room.threat > 5 ? room.threat - 5 : 0;
  }
  return room.threat + 5;
}

}  // namespace engine
