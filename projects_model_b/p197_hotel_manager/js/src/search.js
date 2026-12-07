"use strict";

// Predicate scans, inventory usage, and active-booking ranking.
const { Status } = require("./domain");

function filterStatus(records, status) {
  return records.filter((item) => item.status === status);
}

function usedRooms(state, kind) {
  let count = 0;
  for (const item of filterStatus(state.records, Status.ACTIVE)) {
    if (item.kind === kind) {
      count += 1;
    }
  }
  return count;
}

function activeRates(records) {
  return filterStatus(records, Status.ACTIVE).map((item) => item.rate);
}

function rankedActive(records) {
  return filterStatus(records, Status.ACTIVE).sort((left, right) => {
    if (left.rate !== right.rate) {
      return right.rate - left.rate;
    }
    if (left.bookingId < right.bookingId) {
      return -1;
    }
    if (left.bookingId > right.bookingId) {
      return 1;
    }
    return 0;
  });
}

function topBooking(records) {
  const ranked = rankedActive(records);
  return ranked.length === 0 ? "none" : ranked[0].bookingId;
}

module.exports = { filterStatus, usedRooms, activeRates, rankedActive, topBooking };
