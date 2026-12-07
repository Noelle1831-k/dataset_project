"use strict";

const DEFAULT_K = 5;

function matches(trip, route, low, high, status) {
  if (route !== null && trip.route !== route) {
    return false;
  }
  if (status !== null && trip.status !== status) {
    return false;
  }
  if (low !== null && trip.score < low) {
    return false;
  }
  if (high !== null && trip.score > high) {
    return false;
  }
  return true;
}

function filterTrips(registry, route, low, high, status, descending) {
  const found = [];
  const pool = registry.ordered(descending);
  for (let i = 0; i < pool.length; i += 1) {
    if (matches(pool[i], route, low, high, status)) {
      found.push(pool[i]);
    }
  }
  return found;
}

function compareRank(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.dist !== right.dist) {
    return right.dist - left.dist;
  }
  return left.tripId - right.tripId;
}

function leaderboard(registry, k, route, status) {
  if (k <= 0) {
    return [];
  }
  const pool = filterTrips(registry, route, null, null, status, false);
  pool.sort(compareRank);
  return pool.slice(0, k);
}

function scanRange(registry, low, high) {
  return filterTrips(registry, null, low, high, null, false);
}

function bestByRoute(registry) {
  const winners = new Map();
  registry.items.forEach((trip) => {
    const held = winners.get(trip.route);
    if (held === undefined || compareRank(trip, held) < 0) {
      winners.set(trip.route, trip);
    }
  });
  const routes = Array.from(winners.keys());
  routes.sort();
  const ordered = {};
  routes.forEach((route) => {
    ordered[route] = winners.get(route).tripId;
  });
  return ordered;
}

function countMatches(registry, status) {
  let total = 0;
  registry.items.forEach((trip) => {
    if (trip.status === status) {
      total += 1;
    }
  });
  return total;
}

module.exports = {
  DEFAULT_K,
  matches,
  filterTrips,
  compareRank,
  leaderboard,
  scanRange,
  bestByRoute,
  countMatches,
};
