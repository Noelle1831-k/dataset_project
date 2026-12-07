"use strict";

const STATUS_ACTIVE = "ACTIVE";
const STATUS_PAUSED = "PAUSED";
const STATUS_CLOSED = "CLOSED";
const STATUSES = [STATUS_ACTIVE, STATUS_PAUSED, STATUS_CLOSED];
const MAX_BPS = 10000;
const MAX_DIST = 1000000000;
const MAX_MINS = 1000000000;
const MAX_BUDGET = 1000000000000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function speedBps(dist, mins) {
  if (mins <= 0) {
    return MAX_BPS;
  }
  const raw = Math.floor((dist * 600000) / mins);
  return raw > MAX_BPS ? MAX_BPS : raw;
}

function valueBps(dist, budget) {
  if (budget <= 0) {
    return 0;
  }
  const raw = Math.floor((dist * 100000) / budget);
  return raw > MAX_BPS ? MAX_BPS : raw;
}

function computeScore(dist, mins, budget) {
  const fast = speedBps(dist, mins);
  const worth = valueBps(dist, budget);
  const blended = Math.floor((fast * 3 + worth * 2) / 5);
  return blended > MAX_BPS ? MAX_BPS : blended;
}

function checkRanges(dist, mins, budget) {
  if (dist < 1 || dist > MAX_DIST) {
    throw new DomainError("BAD_DIST");
  }
  if (mins < 0 || mins > MAX_MINS) {
    throw new DomainError("BAD_MINS");
  }
  if (budget < 0 || budget > MAX_BUDGET) {
    throw new DomainError("BAD_BUDGET");
  }
}

function makeTrip(tripId, name, route, dist, mins, budget, status, score) {
  return { tripId, name, route, dist, mins, budget, status, score };
}

function buildTrip(tripId, name, route, dist, mins, budget, status) {
  if (tripId <= 0) {
    throw new DomainError("BAD_ID");
  }
  if (!STATUSES.includes(status)) {
    throw new DomainError("BAD_ENUM");
  }
  checkRanges(dist, mins, budget);
  return makeTrip(tripId, name, route, dist, mins, budget, status,
    computeScore(dist, mins, budget));
}

function statusTransition(current, target) {
  if (current === STATUS_CLOSED) {
    throw new DomainError("CLOSED");
  }
  if (current === target) {
    return target;
  }
  if (!STATUSES.includes(target)) {
    throw new DomainError("BAD_ENUM");
  }
  return target;
}

function isOpen(trip) {
  return trip.status !== STATUS_CLOSED;
}

function cloneTrip(trip) {
  return makeTrip(trip.tripId, trip.name, trip.route, trip.dist, trip.mins,
    trip.budget, trip.status, trip.score);
}

module.exports = {
  STATUS_ACTIVE,
  STATUS_PAUSED,
  STATUS_CLOSED,
  STATUSES,
  MAX_BPS,
  MAX_DIST,
  MAX_MINS,
  MAX_BUDGET,
  DomainError,
  speedBps,
  valueBps,
  computeScore,
  checkRanges,
  makeTrip,
  buildTrip,
  statusTransition,
  isOpen,
  cloneTrip,
};
