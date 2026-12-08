"use strict";

// Domain entities, service categories, and invariant helpers.

const SERVICE_TYPES = ["oil", "tire", "brake", "inspection"];
const YEAR_MIN = 1980;
const YEAR_MAX = 2100;
const MILEAGE_MAX = 10000000;
const INTERVAL_MIN = 1000;
const INTERVAL_MAX = 100000;
const COST_MAX = 1000000;
const MAX_VEHICLES = 64;
const MAX_RECORDS = 64;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function normalizeType(raw) {
  if (!SERVICE_TYPES.includes(raw)) {
    throw new DomainError("VALUE");
  }
  return raw;
}

function buildVehicle(id, make, year, mileage, interval) {
  if (year < YEAR_MIN || year > YEAR_MAX) {
    throw new DomainError("RANGE");
  }
  if (mileage < 0 || mileage > MILEAGE_MAX) {
    throw new DomainError("RANGE");
  }
  if (interval < INTERVAL_MIN || interval > INTERVAL_MAX) {
    throw new DomainError("RANGE");
  }
  return {
    id,
    make,
    year,
    mileage,
    interval,
    due: mileage + interval,
    services: 0,
    cost: 0,
    lastType: "-",
    records: [],
  };
}

function buildRecord(vehicle, seq, kind, km, cost) {
  if (km < vehicle.mileage || km > MILEAGE_MAX) {
    throw new DomainError("RANGE");
  }
  if (cost < 0 || cost > COST_MAX) {
    throw new DomainError("RANGE");
  }
  return { seq, kind, km, cost };
}

function cloneVehicle(vehicle) {
  return {
    ...vehicle,
    records: vehicle.records.map((record) => ({ ...record })),
  };
}

function dueStatus(remaining, interval) {
  if (remaining <= 0) {
    return "OVERDUE";
  }
  if (remaining <= Math.floor(interval / 4)) {
    return "SOON";
  }
  return "OK";
}

module.exports = {
  SERVICE_TYPES,
  YEAR_MIN,
  YEAR_MAX,
  MILEAGE_MAX,
  INTERVAL_MIN,
  INTERVAL_MAX,
  COST_MAX,
  MAX_VEHICLES,
  MAX_RECORDS,
  DomainError,
  normalizeType,
  buildVehicle,
  buildRecord,
  cloneVehicle,
  dueStatus,
};
