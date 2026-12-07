"use strict";

const {
  DomainError, MAX_FLOOR, WEEK_MINUTES, ensureWindow,
} = require("./domain");
const { rankUtilization } = require("./metrics");

function availableRooms(registry, start, duration, seats, floor = undefined) {
  // Filter by seats, optional floor, then interval availability.
  ensureWindow(start, duration, seats);
  if (floor !== undefined && (floor < 0 || floor > MAX_FLOOR)) {
    throw new DomainError("RANGE");
  }
  const candidates = [];
  for (const roomId of registry.roomIds()) {
    const room = registry.getRoom(roomId);
    if (room.capacity < seats) {
      continue;
    }
    if (floor !== undefined && room.floor !== floor) {
      continue;
    }
    if (!registry.isAvailable(roomId, start, duration)) {
      continue;
    }
    candidates.push(room);
  }
  candidates.sort((left, right) => {
    return (left.floor - right.floor) ||
      (left.capacity - right.capacity) ||
      left.roomId.localeCompare(right.roomId);
  });
  return candidates;
}

function leaderboardRows(registry, limit, fromMin = 0, toMin = WEEK_MINUTES) {
  // Clipped booked minutes rank rooms; ties resolve by lexical room ID.
  if (limit < 1 || limit > 50) {
    throw new DomainError("RANGE");
  }
  if (fromMin < 0 || toMin > WEEK_MINUTES || fromMin >= toMin) {
    throw new DomainError("RANGE");
  }
  const window = toMin - fromMin;
  const scored = [];
  for (const roomId of registry.roomIds()) {
    const minutes = registry.bookedMinutes(roomId, fromMin, toMin);
    scored.push({ roomId, minutes, utilBp: rankUtilization(minutes, window) });
  }
  scored.sort((left, right) => {
    return (right.minutes - left.minutes) || left.roomId.localeCompare(right.roomId);
  });
  return scored.slice(0, limit);
}

module.exports = { availableRooms, leaderboardRows };
