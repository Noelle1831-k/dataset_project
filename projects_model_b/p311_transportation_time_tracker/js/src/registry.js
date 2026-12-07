"use strict";

const domain = require("./domain");

function createRegistry() {
  const trips = new Map();
  let sequence = 0;

  function put(trip) {
    trips.set(trip.tid, trip);
    sequence += 1;
    return trip;
  }

  function get(tid) {
    return trips.get(tid);
  }

  function remove(tid) {
    const found = trips.get(tid);
    if (found === undefined) {
      return undefined;
    }
    trips.delete(tid);
    return found;
  }

  function allTrips() {
    return Array.from(trips.values());
  }

  function size() {
    return trips.size;
  }

  function countStatus(status) {
    let total = 0;
    for (const trip of trips.values()) {
      if (trip.status === status) {
        total += 1;
      }
    }
    return total;
  }

  function statusCounts() {
    return [
      countStatus(domain.STATUS_PLANNED),
      countStatus(domain.STATUS_ACTIVE),
      countStatus(domain.STATUS_DONE),
    ];
  }

  function modeCounts() {
    const histogram = {};
    for (const trip of trips.values()) {
      histogram[trip.mode] = (histogram[trip.mode] || 0) + 1;
    }
    return histogram;
  }

  function sequenceValue() {
    return sequence;
  }

  return { put, get, remove, allTrips, size, countStatus, statusCounts,
    modeCounts, sequenceValue };
}

module.exports = { createRegistry };
