"use strict";

function createRegistry() {
  const trips = new Map();

  function add(trip) {
    if (trips.has(trip.tripId)) {
      return false;
    }
    trips.set(trip.tripId, trip);
    return true;
  }

  function put(trip) {
    trips.set(trip.tripId, trip);
  }

  function remove(tripId) {
    const trip = trips.get(tripId);
    trips.delete(tripId);
    return trip !== undefined ? trip : null;
  }

  function get(tripId) {
    return trips.get(tripId) ?? null;
  }

  function ids() {
    return Array.from(trips.keys()).sort();
  }

  function all() {
    return ids().map((id) => trips.get(id));
  }

  function size() {
    return trips.size;
  }

  function countMode(mode) {
    let total = 0;
    for (const trip of trips.values()) {
      if (trip.mode === mode) {
        total += 1;
      }
    }
    return total;
  }

  function totals() {
    let days = 0;
    let budget = 0;
    for (const trip of trips.values()) {
      days += trip.days;
      budget += trip.budget;
    }
    return { days, budget };
  }

  return { add, put, remove, get, ids, all, size, countMode, totals, has: (id) => trips.has(id) };
}

module.exports = { createRegistry };
