"use strict";

const { predict } = require("./domain");

function filterCorridor(registry, corridor, hour, maxDelay) {
  const rows = [];
  for (const segment of registry.inCorridor(corridor)) {
    if (segment.status === "OPEN") {
      const forecast = predict(segment, hour);
      if (forecast.delay <= maxDelay) {
        rows.push({ id: segment.sid, delay: forecast.delay });
      }
    }
  }
  rows.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return rows;
}

function leaderboard(registry, hour, limit) {
  const rows = [];
  for (const segment of registry.openSegments()) {
    const forecast = predict(segment, hour);
    rows.push({ id: segment.sid, delay: forecast.delay, level: forecast.level });
  }
  rows.sort((left, right) => {
    if (right.delay !== left.delay) {
      return right.delay - left.delay;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  return { rows: rows.slice(0, limit), total: rows.length };
}

function corridorCounts(registry) {
  const counts = {};
  for (const segment of registry.segments()) {
    counts[segment.corridor] = (counts[segment.corridor] || 0) + 1;
  }
  return counts;
}

module.exports = { filterCorridor, leaderboard, corridorCounts };
