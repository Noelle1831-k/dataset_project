"use strict";

const MODE_NAMES = Object.freeze(["walk", "bike", "car", "bus", "train"]);
const MODE_SPEEDS = Object.freeze({
  walk: 5000,
  bike: 15000,
  car: 30000,
  bus: 20000,
  train: 60000,
});
const STATUS_NAMES = Object.freeze(["planned", "active", "done"]);
const STATUS_PLANNED = 0;
const STATUS_ACTIVE = 1;
const STATUS_DONE = 2;
const TRAFFIC_MODES = Object.freeze(["car", "bus"]);

function computeEstimate(mode, distanceM, baseMin, trafficBps, waitMin) {
  const speed = MODE_SPEEDS[mode];
  const travel = Math.floor((distanceM * 60 + speed - 1) / speed);
  const factor = TRAFFIC_MODES.includes(mode) ? trafficBps : 0;
  const adjusted = Math.floor((travel * (10000 + factor) + 9999) / 10000);
  return baseMin + waitMin + adjusted;
}

function createTrip(tid, mode, distanceM, baseMin, trafficBps, waitMin) {
  return {
    tid,
    mode,
    distanceM,
    baseMin,
    trafficBps,
    waitMin,
    status: STATUS_PLANNED,
    actualMin: -1,
    estimateMin: computeEstimate(mode, distanceM, baseMin, trafficBps, waitMin),
  };
}

function refreshEstimate(trip) {
  trip.estimateMin = computeEstimate(
    trip.mode, trip.distanceM, trip.baseMin, trip.trafficBps, trip.waitMin
  );
  return trip.estimateMin;
}

function cloneTrip(trip) {
  return { ...trip };
}

function statusName(status) {
  if (status === STATUS_ACTIVE) {
    return "active";
  }
  if (status === STATUS_DONE) {
    return "done";
  }
  return "planned";
}

function isLate(trip) {
  return trip.status === STATUS_DONE && trip.actualMin > trip.estimateMin;
}

function lateMinutes(trip) {
  return isLate(trip) ? trip.actualMin - trip.estimateMin : 0;
}

module.exports = {
  MODE_NAMES,
  MODE_SPEEDS,
  STATUS_NAMES,
  STATUS_PLANNED,
  STATUS_ACTIVE,
  STATUS_DONE,
  computeEstimate,
  createTrip,
  refreshEstimate,
  cloneTrip,
  statusName,
  isLate,
  lateMinutes,
};
