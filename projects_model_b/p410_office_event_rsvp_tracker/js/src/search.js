"use strict";

const { reservationCounts, rateBp } = require("./domain");

function filterReservations(registry, eventId, status) {
  const event = registry.get(eventId);
  if (!event) return { code: "ERR NOT_FOUND", guests: [] };
  const guests = Array.from(event.guests.entries())
    .filter((entry) => entry[1] === status)
    .map((entry) => entry[0])
    .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
  return { code: null, guests };
}

function leaderboard(registry, limit = 3) {
  const rows = [];
  for (const event of registry.allEvents()) {
    const counts = reservationCounts(event);
    rows.push({ id: event.id, yes: counts.yes,
      fill_bp: rateBp(counts.yes, event.capacity) });
  }
  rows.sort((left, right) => (right.yes - left.yes) ||
    (right.fill_bp - left.fill_bp) ||
    (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return rows.slice(0, limit);
}

module.exports = { filterReservations, leaderboard };
