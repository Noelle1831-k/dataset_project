"use strict";

const domain = require("./domain");

function matches(trip, mode, status, low, high) {
  if (mode !== null && trip.mode !== mode) {
    return false;
  }
  if (status !== null && domain.statusName(trip.status) !== status) {
    return false;
  }
  return trip.distanceM >= low && trip.distanceM <= high;
}

function sortValue(trip, sortKey) {
  if (sortKey === "distance") {
    return trip.distanceM;
  }
  if (sortKey === "estimate") {
    return trip.estimateMin;
  }
  if (sortKey === "actual") {
    return trip.actualMin;
  }
  return trip.tid;
}

function compareId(left, right) {
  if (left.tid < right.tid) {
    return -1;
  }
  if (left.tid > right.tid) {
    return 1;
  }
  return 0;
}

function selectTrips(trips, options) {
  const { mode, status, low, high, sortKey, order, limit } = options;
  const selected = trips.filter((trip) => matches(trip, mode, status, low, high));
  selected.sort((left, right) => {
    const a = sortValue(left, sortKey);
    const b = sortValue(right, sortKey);
    if (a < b) {
      return order === "desc" ? 1 : -1;
    }
    if (a > b) {
      return order === "desc" ? -1 : 1;
    }
    return compareId(left, right);
  });
  if (limit > 0 && selected.length > limit) {
    return selected.slice(0, limit);
  }
  return selected;
}

function createSearch() {
  function bestByEstimate(trips, limit) {
    const ranked = trips.slice().sort((left, right) => {
      if (left.estimateMin !== right.estimateMin) {
        return right.estimateMin - left.estimateMin;
      }
      return compareId(left, right);
    });
    return ranked.slice(0, limit);
  }
  return { matches, selectTrips, bestByEstimate };
}

module.exports = { matches, selectTrips, createSearch };
