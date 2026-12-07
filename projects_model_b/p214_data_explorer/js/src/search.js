"use strict";

const { isFilterOp } = require("./domain");

function compare(value, op, threshold) {
  if (op === "LT") {
    return value < threshold;
  }
  if (op === "LE") {
    return value <= threshold;
  }
  if (op === "EQ") {
    return value === threshold;
  }
  if (op === "NE") {
    return value !== threshold;
  }
  if (op === "GE") {
    return value >= threshold;
  }
  return value > threshold;
}

function compareObservations(left, right) {
  if (left.value !== right.value) {
    return left.value - right.value;
  }
  if (left.key < right.key) {
    return -1;
  }
  if (left.key > right.key) {
    return 1;
  }
  return 0;
}

function filterObservations(dataset, op, threshold, tag) {
  const matches = [];
  for (const observation of dataset.rows.values()) {
    if (tag !== undefined && observation.tag !== tag) {
      continue;
    }
    if (compare(observation.value, op, threshold)) {
      matches.push(observation);
    }
  }
  matches.sort(compareObservations);
  return matches;
}

function topValues(dataset, limit) {
  const ordered = Array.from(dataset.rows.values());
  ordered.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.key < right.key ? -1 : left.key > right.key ? 1 : 0;
  });
  return ordered.slice(0, limit);
}

function validateFilterOp(op) {
  return isFilterOp(op);
}

module.exports = {
  compare,
  compareObservations,
  filterObservations,
  topValues,
  validateFilterOp,
};
