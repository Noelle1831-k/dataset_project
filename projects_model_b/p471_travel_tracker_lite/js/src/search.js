"use strict";

function matches(trip, params) {
  if (params.mode !== undefined && trip.mode !== params.mode) {
    return false;
  }
  if (params.minDays !== undefined && trip.days < params.minDays) {
    return false;
  }
  if (params.maxDays !== undefined && trip.days > params.maxDays) {
    return false;
  }
  if (params.minScore !== undefined && trip.score < params.minScore) {
    return false;
  }
  return true;
}

function compareRows(left, right, sortKey, descending) {
  let delta = 0;
  if (sortKey === "days") {
    delta = left.days - right.days;
  } else if (sortKey === "budget") {
    delta = left.budget - right.budget;
  } else if (sortKey === "score") {
    delta = left.score - right.score;
  } else {
    delta = left.tripId < right.tripId ? -1 : left.tripId > right.tripId ? 1 : 0;
    if (delta !== 0) {
      return descending ? -delta : delta;
    }
    return 0;
  }
  if (delta !== 0) {
    return descending ? -delta : delta;
  }
  return left.tripId < right.tripId ? -1 : left.tripId > right.tripId ? 1 : 0;
}

function select(registry, params, sortKey, descending, limit) {
  const rows = registry.all().filter((trip) => matches(trip, params));
  rows.sort((left, right) => compareRows(left, right, sortKey, descending));
  if (limit !== null) {
    return rows.slice(0, limit);
  }
  return rows;
}

function leaderboard(registry, top) {
  const rows = registry.all();
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.tripId < right.tripId ? -1 : left.tripId > right.tripId ? 1 : 0;
  });
  return rows.slice(0, top);
}

module.exports = { matches, select, leaderboard };
