"use strict";

const { STATUS_CLOSED, cloneTrip } = require("./domain");

function createRegistry() {
  const items = new Map();
  let distTotal = 0;
  let minsTotal = 0;
  let budgetTotal = 0;

  function uncount(trip) {
    distTotal -= trip.dist;
    minsTotal -= trip.mins;
    budgetTotal -= trip.budget;
  }

  function size() {
    return items.size;
  }

  function has(tripId) {
    return items.has(tripId);
  }

  function get(tripId) {
    const trip = items.get(tripId);
    return trip === undefined ? null : trip;
  }

  function add(trip) {
    items.set(trip.tripId, trip);
    distTotal += trip.dist;
    minsTotal += trip.mins;
    budgetTotal += trip.budget;
  }

  function replace(trip) {
    const old = items.get(trip.tripId);
    if (old !== undefined) {
      uncount(old);
    }
    items.set(trip.tripId, trip);
    distTotal += trip.dist;
    minsTotal += trip.mins;
    budgetTotal += trip.budget;
  }

  function drop(tripId) {
    const trip = items.get(tripId);
    if (trip === undefined) {
      return null;
    }
    items.delete(tripId);
    uncount(trip);
    return trip;
  }

  function ordered(descending) {
    const keys = Array.from(items.keys());
    keys.sort((left, right) => (descending ? right - left : left - right));
    return keys.map((key) => items.get(key));
  }

  function routeIds(route) {
    const found = [];
    items.forEach((trip) => {
      if (trip.route === route) {
        found.push(trip.tripId);
      }
    });
    found.sort((left, right) => left - right);
    return found;
  }

  function closedBudget() {
    let total = 0;
    items.forEach((trip) => {
      if (trip.status === STATUS_CLOSED) {
        total += trip.budget;
      }
    });
    return total;
  }

  function snapshotAll() {
    const copies = {};
    items.forEach((trip, key) => {
      copies[key] = cloneTrip(trip);
    });
    return copies;
  }

  function totals() {
    return { dist: distTotal, mins: minsTotal, budget: budgetTotal };
  }

  return {
    items,
    size,
    has,
    get,
    add,
    replace,
    drop,
    ordered,
    routeIds,
    closedBudget,
    snapshotAll,
    totals,
  };
}

module.exports = { createRegistry };
