// Room scans, predicate filters and multi-key top-K leaderboards.
function roomScan(dungeon) {
  const out = [];
  let slot = 1;
  while (slot <= dungeon.depth) {
    const room = dungeon.rooms[slot - 1];
    out.push({ slot, room: room === undefined ? null : room });
    slot += 1;
  }
  return out;
}

function filledRooms(dungeon) {
  const out = [];
  for (const row of roomScan(dungeon)) {
    if (row.room !== null) {
      out.push(row);
    }
  }
  return out;
}

function meets(encounter, minThreat, maxReward) {
  return encounter.threat >= minThreat && encounter.reward <= maxReward;
}

function filterRooms(dungeon, minThreat, maxReward) {
  const out = [];
  for (const row of filledRooms(dungeon)) {
    if (meets(row.room, minThreat, maxReward)) {
      out.push(row);
    }
  }
  return out;
}

function topRooms(dungeon, limit) {
  const pool = filledRooms(dungeon).slice();
  pool.sort((left, right) => {
    if (left.room.reward !== right.room.reward) {
      return right.room.reward - left.room.reward;
    }
    if (left.room.threat !== right.room.threat) {
      return left.room.threat - right.room.threat;
    }
    return left.slot - right.slot;
  });
  return pool.slice(0, Math.min(limit, pool.length));
}

module.exports = { roomScan, filledRooms, meets, filterRooms, topRooms };
