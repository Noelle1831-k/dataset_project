"use strict";

const BPS_SCALE = 10000;
const CRITICAL_BELOW = 5000;
const LOW_BELOW = 7000;
const MODERATE_BELOW = 8500;
const MAX_TOTAL = 1000000;
const HEAT_CRITICAL = "CRITICAL";
const HEAT_LOW = "LOW";
const HEAT_MODERATE = "MODERATE";
const HEAT_HIGH = "HIGH";

function coverageBps(covered, total) {
  if (total <= 0) return 0;
  return Math.floor((covered * BPS_SCALE) / total);
}

function heatFor(bps) {
  if (bps < CRITICAL_BELOW) return HEAT_CRITICAL;
  if (bps < LOW_BELOW) return HEAT_LOW;
  if (bps < MODERATE_BELOW) return HEAT_MODERATE;
  return HEAT_HIGH;
}

function createRecord(fileId, path, total, covered) {
  if (!fileId || !path) return null;
  if (!Number.isInteger(total) || total < 1 || total > MAX_TOTAL) return null;
  if (!Number.isInteger(covered) || covered < 0 || covered > total) return null;
  const bps = coverageBps(covered, total);
  return { fileId, path, total, covered, bps, heat: heatFor(bps) };
}

function replaceMeasurements(record, total, covered) {
  if (!record || total < 1 || total > MAX_TOTAL || covered < 0 || covered > total) {
    return null;
  }
  return createRecord(record.fileId, record.path, total, covered);
}

function isValidRecord(record) {
  if (!record || !record.fileId || !record.path) return false;
  if (record.total < 1 || record.covered < 0 || record.covered > record.total) {
    return false;
  }
  const expected = coverageBps(record.covered, record.total);
  return record.bps === expected && record.heat === heatFor(expected);
}

module.exports = {
  BPS_SCALE, CRITICAL_BELOW, LOW_BELOW, MODERATE_BELOW, MAX_TOTAL,
  HEAT_CRITICAL, HEAT_LOW, HEAT_MODERATE, HEAT_HIGH,
  coverageBps, heatFor, createRecord, replaceMeasurements, isValidRecord
};
