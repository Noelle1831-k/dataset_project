"use strict";

const { roomUsage } = require("./query");

function usageFor(store, roomId) {
  return roomUsage(store, roomId);
}

function rankedRooms(store, limit) {
  const rows = [];
  for (const roomId of store.rooms.keys()) {
    const usage = usageFor(store, roomId);
    rows.push({
      roomId,
      minutes: usage.minutes,
      revenue: usage.revenue,
      bookings: usage.bookings,
    });
  }
  rows.sort((left, right) => {
    if (left.minutes !== right.minutes) {
      return right.minutes - left.minutes;
    }
    if (left.revenue !== right.revenue) {
      return right.revenue - left.revenue;
    }
    return left.roomId - right.roomId;
  });
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function formatRank(rows) {
  const lines = ["OK RANK " + rows.length];
  let position = 0;
  for (const row of rows) {
    position += 1;
    lines.push(
      "R " +
        position +
        " " +
        row.roomId +
        " " +
        row.minutes +
        " " +
        row.bookings +
        " " +
        row.revenue
    );
  }
  return lines;
}

module.exports = { rankedRooms, formatRank };
