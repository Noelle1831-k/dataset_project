"use strict";

// In-memory trip container, lookup index and derived status predicates.

const MAX_TRIPS = 64;
const TODAY = 1000;
const FLAG_BUDGET = 200000;
const FLAG_SCORE = 50;
const FLAG_HORIZON = 14;
const MAX_DAY = 3650;
const MAX_BUDGET = 10000000;
const MAX_SCORE = 100;

const PAST = "PAST";
const FUTURE = "FUTURE";
const ACTIVE = "ACTIVE";

function makeStore() {
  return { trips: [], stack: [] };
}

function countOf(store) {
  return store.trips.length;
}

function findIndex(store, tid) {
  let idx = 0;
  while (idx < store.trips.length) {
    if (store.trips[idx].id === tid) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function getTrip(store, tid) {
  const idx = findIndex(store, tid);
  if (idx < 0) {
    return null;
  }
  return store.trips[idx];
}

function cloneTrip(trip) {
  return {
    id: trip.id,
    dest: trip.dest,
    start: trip.start,
    end: trip.end,
    budget: trip.budget,
    score: trip.score,
    acts: trip.acts.slice(),
  };
}

function addTrip(store, trip) {
  if (countOf(store) >= MAX_TRIPS) {
    return false;
  }
  store.trips.push(trip);
  return true;
}

function removeAt(store, idx) {
  if (idx < 0 || idx >= countOf(store)) {
    return false;
  }
  store.trips.splice(idx, 1);
  return true;
}

function statusOf(trip) {
  if (trip.end < TODAY) {
    return PAST;
  }
  if (trip.start > TODAY) {
    return FUTURE;
  }
  return ACTIVE;
}

function durationOf(trip) {
  return trip.end - trip.start + 1;
}

function isFlagged(trip) {
  if (trip.budget > FLAG_BUDGET) {
    return true;
  }
  if (trip.score < FLAG_SCORE) {
    return true;
  }
  if (trip.start > TODAY && trip.start - TODAY <= FLAG_HORIZON) {
    return true;
  }
  return false;
}

function statusCounts(store) {
  const tally = {};
  tally[PAST] = 0;
  tally[FUTURE] = 0;
  tally[ACTIVE] = 0;
  for (let i = 0; i < store.trips.length; i += 1) {
    const status = statusOf(store.trips[i]);
    tally[status] += 1;
  }
  return tally;
}

module.exports = {
  MAX_TRIPS, TODAY, FLAG_BUDGET, FLAG_SCORE, FLAG_HORIZON, MAX_DAY, MAX_BUDGET,
  MAX_SCORE, PAST, FUTURE, ACTIVE,
  makeStore, countOf, findIndex, getTrip, cloneTrip, addTrip, removeAt,
  statusOf, durationOf, isFlagged, statusCounts,
};
