"use strict";

const MAX_ROWS = 1000;
const ALERT_MAGNITUDE = 500000000;
const FILTER_OPS = ["LT", "LE", "EQ", "NE", "GE", "GT"];

function createObservation(key, value, tag) {
  return { key, value, tag };
}

function createDataset(datasetId, name) {
  const rows = new Map();
  return {
    datasetId,
    name,
    rows,
    get(key) {
      return rows.get(key);
    },
    put(observation) {
      if (!rows.has(observation.key) && rows.size >= MAX_ROWS) {
        return false;
      }
      rows.set(observation.key, observation);
      return true;
    },
    discard(key) {
      const found = rows.get(key);
      if (found === undefined) {
        return undefined;
      }
      rows.delete(key);
      return found;
    },
    count() {
      return rows.size;
    },
  };
}

function isFilterOp(op) {
  return FILTER_OPS.includes(op);
}

function alertFor(value) {
  return Math.abs(value) >= ALERT_MAGNITUDE;
}

module.exports = {
  MAX_ROWS,
  ALERT_MAGNITUDE,
  FILTER_OPS,
  createObservation,
  createDataset,
  isFilterOp,
  alertFor,
};
