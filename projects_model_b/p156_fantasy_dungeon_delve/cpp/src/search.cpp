#include "common.hpp"

namespace engine {
using namespace std;

vector<RoomRef> srch_room_scan(const Dungeon &dungeon) {
  vector<RoomRef> out;
  int slot = 1;
  while (slot <= dungeon.depth) {
    const Room *room = &dungeon.rooms[static_cast<size_t>(slot - 1)];
    out.push_back(RoomRef(slot, room));
    slot += 1;
  }
  return out;
}

vector<RoomRef> srch_filled(const Dungeon &dungeon) {
  vector<RoomRef> out;
  for (const RoomRef &row : srch_room_scan(dungeon)) {
    if (row.second->filled) {
      out.push_back(row);
    }
  }
  return out;
}

bool srch_meets(const Room &room, i64 minThreat, i64 maxReward) {
  return room.threat >= minThreat && room.reward <= maxReward;
}

vector<RoomRef> srch_filter(const Dungeon &dungeon, i64 minThreat, i64 maxReward) {
  vector<RoomRef> out;
  for (const RoomRef &row : srch_filled(dungeon)) {
    if (srch_meets(*row.second, minThreat, maxReward)) {
      out.push_back(row);
    }
  }
  return out;
}

vector<RoomRef> srch_top(const Dungeon &dungeon, i64 limit) {
  vector<RoomRef> pool = srch_filled(dungeon);
  sort(pool.begin(), pool.end(), [](const RoomRef &left, const RoomRef &right) {
    if (left.second->reward != right.second->reward) {
      return left.second->reward > right.second->reward;
    }
    if (left.second->threat != right.second->threat) {
      return left.second->threat < right.second->threat;
    }
    return left.first < right.first;
  });
  if (limit >= 0 && limit < static_cast<i64>(pool.size())) {
    pool.resize(static_cast<size_t>(limit));
  }
  return pool;
}

}  // namespace engine
