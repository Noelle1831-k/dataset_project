"use strict";

// Domain entities, status constants, scoring policy and invariant checks.

const MODES = ["bus", "train", "taxi"];
const STATUS_ACTIVE = "ACTIVE";
const STATUS_DELAYED = "DELAYED";
const STATUS_FULL = "FULL";
const STATUS_IDLE = "IDLE";
const STATUSES = [STATUS_ACTIVE, STATUS_DELAYED, STATUS_FULL, STATUS_IDLE];

const DELAY_ALERT_SEC = 300;
const MIN_STOP_INDEX = 0;
const MAX_STOP_INDEX = 999;
const MIN_DELAY_SEC = -600;
const MAX_DELAY_SEC = 3600;
const CAP_MIN = 1;
const CAP_MAX = 200;

const SCORE_BASE = 10000;
const LOAD_DIVISOR = 4;
const DELAY_FACTOR = 4;
const DELAY_PENALTY_CAP = 4000;

function createVehicle(vid, mode, route, capacity) {
  return {
    vid, mode, route, capacity,
    stopIndex: 0,
    delaySec: 0,
    passengers: 0,
  };
}

function cloneVehicle(vehicle) {
  return {
    vid: vehicle.vid,
    mode: vehicle.mode,
    route: vehicle.route,
    capacity: vehicle.capacity,
    stopIndex: vehicle.stopIndex,
    delaySec: vehicle.delaySec,
    passengers: vehicle.passengers,
  };
}

function statusOf(vehicle) {
  if (vehicle.passengers >= vehicle.capacity) return STATUS_FULL;
  if (vehicle.delaySec > DELAY_ALERT_SEC) return STATUS_DELAYED;
  if (vehicle.passengers === 0) return STATUS_IDLE;
  return STATUS_ACTIVE;
}

function loadPenalty(vehicle) {
  if (vehicle.capacity <= 0) return DELAY_PENALTY_CAP;
  const scaled = Math.floor((vehicle.passengers * SCORE_BASE) / vehicle.capacity);
  return Math.floor(scaled / LOAD_DIVISOR);
}

function delayPenalty(vehicle) {
  if (vehicle.delaySec <= 0) return 0;
  const raw = vehicle.delaySec * DELAY_FACTOR;
  return raw < DELAY_PENALTY_CAP ? raw : DELAY_PENALTY_CAP;
}

function scoreOf(vehicle) {
  const total = SCORE_BASE - loadPenalty(vehicle) - delayPenalty(vehicle);
  return total < 0 ? 0 : total;
}

function passengersFit(vehicle, passengers) {
  return passengers >= 0 && passengers <= vehicle.capacity;
}

module.exports = {
  MODES, STATUSES, STATUS_ACTIVE, STATUS_DELAYED, STATUS_FULL, STATUS_IDLE,
  DELAY_ALERT_SEC, MIN_STOP_INDEX, MAX_STOP_INDEX, MIN_DELAY_SEC, MAX_DELAY_SEC,
  CAP_MIN, CAP_MAX, SCORE_BASE,
  createVehicle, cloneVehicle, statusOf, loadPenalty, delayPenalty, scoreOf, passengersFit,
};
