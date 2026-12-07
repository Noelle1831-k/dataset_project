"use strict";

function filterRoster(rows, kind) {
  if (kind === undefined || kind === null) {
    return rows.slice();
  }
  return rows.filter((alien) => alien.kind === kind);
}

function topAliens(rows, limit) {
  if (limit < 1) {
    return [];
  }
  return rows
    .slice()
    .sort((left, right) => (right.points - left.points) || (left.aid - right.aid))
    .slice(0, limit);
}

function scanKinds(rows) {
  const counts = { SCOUT: 0, DRONE: 0, TANK: 0 };
  for (const alien of rows) {
    if (Object.prototype.hasOwnProperty.call(counts, alien.kind)) {
      counts[alien.kind] += 1;
    }
  }
  return counts;
}

function livingInBand(rows, low, high) {
  return rows.filter((alien) => alien.alive && alien.x >= low && alien.x <= high);
}

module.exports = { filterRoster, topAliens, scanKinds, livingInBand };
