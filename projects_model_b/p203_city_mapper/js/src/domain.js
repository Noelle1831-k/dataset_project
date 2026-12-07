"use strict";
// Domain constants, entities, and exact integer invariants.
const MODES = ["walk", "cycle", "bus", "rail"];
const STATUSES = ["open", "closed"];
const TEXT_PATTERN = /^[A-Za-z0-9_.:-]{1,24}$/;

class CityError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validId(value) {
  return typeof value === "string" && /^[A-Za-z0-9][A-Za-z0-9_-]{0,11}$/.test(value);
}

function checkedInt(value, low, high) {
  if (typeof value !== "number" || !Number.isSafeInteger(value)) {
    throw new CityError("ARG");
  }
  if (value < low || value > high) {
    throw new CityError("ARG");
  }
  return value;
}

function checkedMode(value) {
  if (!MODES.includes(value)) throw new CityError("ARG");
  return value;
}

function checkedStatus(value) {
  if (!STATUSES.includes(value)) throw new CityError("ARG");
  return value;
}

function buildStation(fields) {
  if (!validId(fields.id)) throw new CityError("ARG");
  return {
    id: fields.id,
    zone: checkedInt(fields.zone, 1, 10),
    hub: checkedInt(fields.hub, 0, 1)
  };
}

function buildRoute(fields) {
  if (!validId(fields.id) || !validId(fields.from) || !validId(fields.to)) {
    throw new CityError("ARG");
  }
  if (fields.from === fields.to) throw new CityError("ARG");
  return {
    id: fields.id,
    from: fields.from,
    to: fields.to,
    mode: checkedMode(fields.mode),
    minutes: checkedInt(fields.minutes, 1, 1440),
    distance: checkedInt(fields.distance, 1, 100000),
    fare: checkedInt(fields.fare, 0, 100000),
    emission: checkedInt(fields.emission, 0, 100000),
    traffic: checkedInt(fields.traffic === undefined ? 0 : fields.traffic, 0, 5000),
    status: "open"
  };
}

function effectiveMinutes(route) {
  return Math.floor((route.minutes * (10000 + route.traffic) + 9999) / 10000);
}

module.exports = {
  MODES, STATUSES, TEXT_PATTERN, CityError, validId, checkedInt,
  checkedMode, checkedStatus, buildStation, buildRoute, effectiveMinutes
};
