"use strict";

function createRegistry() {
  const items = new Map();

  function get(tripId) {
    const trip = items.get(tripId);
    return trip === undefined ? null : trip;
  }

  function add(trip) {
    if (items.has(trip.id)) return "EXISTS";
    items.set(trip.id, trip);
    return "";
  }

  function remove(tripId) {
    const trip = get(tripId);
    items.delete(tripId);
    return trip;
  }

  function replace(trip) {
    items.set(trip.id, trip);
  }

  function restore(tripId, snapshot) {
    if (snapshot === null) items.delete(tripId);
    else items.set(tripId, snapshot);
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function count() {
    return items.size;
  }

  function counters() {
    let totalDays = 0;
    let totalCost = 0;
    for (const trip of items.values()) {
      totalDays += trip.days;
      totalCost += trip.cost;
    }
    return { count: items.size, total_days: totalDays, total_cost: totalCost };
  }

  return { get, add, remove, replace, restore, all, count, counters };
}

module.exports = { createRegistry };
