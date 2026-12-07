"use strict";

const { computeScore, classifyRisk } = require("./domain");

function matches(record, options) {
  const score = computeScore(record);
  if (options.risk !== undefined && classifyRisk(record) !== options.risk) {
    return false;
  }
  if (options.min !== undefined && score < options.min) {
    return false;
  }
  if (options.max !== undefined && score > options.max) {
    return false;
  }
  return true;
}

function compareRecords(left, right) {
  const delta = computeScore(right) - computeScore(left);
  if (delta !== 0) {
    return delta;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function selectRecords(records, options) {
  const candidates = records.filter((item) => matches(item, options));
  candidates.sort(compareRecords);
  if (options.top <= 0) {
    return [];
  }
  return candidates.slice(0, options.top);
}

module.exports = { matches, compareRecords, selectRecords };
