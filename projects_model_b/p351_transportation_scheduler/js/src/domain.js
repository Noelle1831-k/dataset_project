"use strict";

const { ProtocolError, parseToken, parseIntStrict } = require("./lexer");

const MODES = ["bus", "car", "rail", "walk"];
const MODE_PENALTY = { bus: 0, rail: 50, car: 150, walk: 400 };
const MUTABLE = ["mode", "duration_min", "cost_cents", "seats"];
const REGISTER_KEYS = [
  "id", "origin", "destination", "mode", "distance_m",
  "duration_min", "cost_cents", "seats",
];

function validMode(value) {
  if (!MODES.includes(value)) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  return value;
}

function createTrip(pairs) {
  if (REGISTER_KEYS.some((key) => pairs[key] === undefined)) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  return {
    id: parseToken(pairs.id),
    origin: parseToken(pairs.origin),
    destination: parseToken(pairs.destination),
    mode: validMode(pairs.mode),
    distance_m: parseIntStrict(pairs.distance_m, 0, 2000000),
    duration_min: parseIntStrict(pairs.duration_min, 1, 10000),
    cost_cents: parseIntStrict(pairs.cost_cents, 0, 10000000),
    seats: parseIntStrict(pairs.seats, 0, 1000),
  };
}

function applyChanges(trip, pairs) {
  const changed = Object.keys(pairs).filter((key) => key !== "id");
  if (changed.length === 0) {
    throw new ProtocolError("ERR BAD_FIELD");
  }
  for (const key of changed) {
    if (!MUTABLE.includes(key)) {
      throw new ProtocolError("ERR BAD_FIELD");
    }
  }
  const next = { ...trip };
  if (pairs.mode !== undefined) {
    next.mode = validMode(pairs.mode);
  }
  if (pairs.duration_min !== undefined) {
    next.duration_min = parseIntStrict(pairs.duration_min, 1, 10000);
  }
  if (pairs.cost_cents !== undefined) {
    next.cost_cents = parseIntStrict(pairs.cost_cents, 0, 10000000);
  }
  if (pairs.seats !== undefined) {
    next.seats = parseIntStrict(pairs.seats, 0, 1000);
  }
  return next;
}

function scoreOf(trip) {
  return trip.duration_min * 100 + Math.floor(trip.cost_cents / 100)
    + MODE_PENALTY[trip.mode];
}

module.exports = {
  MODES, MODE_PENALTY, MUTABLE, REGISTER_KEYS,
  createTrip, applyChanges, scoreOf, validMode,
};
