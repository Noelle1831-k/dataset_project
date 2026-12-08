"use strict";

const KINDS = ["RAW", "SCI", "CONV", "PCT"];
const STATUS_ACTIVE = "ACTIVE";
const STATUS_ARCHIVED = "ARCHIVED";
const STATUSES = [STATUS_ACTIVE, STATUS_ARCHIVED];
const FIELDS = ["name", "kind", "status", "value"];
const VALUE_LIMIT = 1000000000000000;
const BP_LIMIT = 10000;
const PCT_BASE = 1000000;
const MANTISSA_LIMIT = 1000000000;
const EXP_LIMIT = 9;
const UNIT_FACTORS = {
  M: 1000000,
  CM: 10000,
  MM: 1000,
  KM: 1000000000,
  IN: 25400,
  FT: 304800
};

function createRecord(rid, name, kind, value) {
  return { rid, name, kind, value, status: STATUS_ACTIVE, ops: 0, rev: 1 };
}

function truncDiv(numerator, denominator) {
  if (denominator === 0) return 0;
  const magnitude = Math.floor(Math.abs(numerator) / Math.abs(denominator));
  const signsDiffer = (numerator < 0) !== (denominator < 0);
  return signsDiffer ? -magnitude : magnitude;
}

function calcSci(mantissa, exponent) {
  if (Math.abs(mantissa) > MANTISSA_LIMIT) return null;
  if (exponent < -EXP_LIMIT || exponent > EXP_LIMIT) return null;
  let value;
  if (exponent >= 0) {
    const scale = Math.pow(10, exponent);
    if (Math.abs(mantissa) > VALUE_LIMIT / scale) return null;
    value = mantissa * scale;
  } else {
    value = truncDiv(mantissa, Math.pow(10, -exponent));
  }
  if (value > VALUE_LIMIT || value < -VALUE_LIMIT) return null;
  return value;
}

function calcPct(basisPoints) {
  if (basisPoints < 0 || basisPoints > BP_LIMIT) return null;
  return Math.floor((PCT_BASE * basisPoints) / BP_LIMIT);
}

function calcUnit(amount, unit) {
  const factor = UNIT_FACTORS[unit];
  if (factor === undefined) return null;
  if (Math.abs(amount) > VALUE_LIMIT / factor) return null;
  return amount * factor;
}

function snapshot(record) {
  return {
    rid: record.rid,
    name: record.name,
    kind: record.kind,
    value: record.value,
    status: record.status,
    ops: record.ops,
    rev: record.rev
  };
}

function restore(image) {
  const record = createRecord(image.rid, image.name, image.kind, image.value);
  record.status = image.status;
  record.ops = image.ops;
  record.rev = image.rev;
  return record;
}

function touch(record) {
  record.ops += 1;
  record.rev += 1;
  return record;
}

function classify(record) {
  if (record === null || record === undefined) return "MISSING";
  return record.status + ":" + record.kind;
}

module.exports = {
  KINDS,
  STATUS_ACTIVE,
  STATUS_ARCHIVED,
  STATUSES,
  FIELDS,
  VALUE_LIMIT,
  BP_LIMIT,
  PCT_BASE,
  MANTISSA_LIMIT,
  EXP_LIMIT,
  UNIT_FACTORS,
  createRecord,
  truncDiv,
  calcSci,
  calcPct,
  calcUnit,
  snapshot,
  restore,
  touch,
  classify
};
