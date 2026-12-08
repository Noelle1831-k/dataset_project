"use strict";

const MAX_DATASETS = 32;
const MAX_OBSERVATIONS = 1000;

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_UNKNOWN = "ERR UNKNOWN";
const ERR_BAD_ARG = "ERR BAD_ARG";
const ERR_RANGE = "ERR RANGE";
const ERR_DUP_ID = "ERR DUP_ID";
const ERR_NO_ID = "ERR NO_ID";
const ERR_EMPTY = "ERR EMPTY";
const ERR_LIMIT = "ERR LIMIT";

function createDataset(dsId, label, created) {
  return { dsId, label, values: [], created };
}

function countObservations(dataset) {
  return dataset.values.length;
}

function distinctCount(dataset) {
  const seen = new Set();
  for (const value of dataset.values) {
    seen.add(value);
  }
  return seen.size;
}

function cloneDataset(dataset) {
  return {
    dsId: dataset.dsId,
    label: dataset.label,
    values: dataset.values.slice(),
    created: dataset.created,
  };
}

function truncDiv(numerator, denominator) {
  if (numerator >= 0) {
    return Math.floor(numerator / denominator);
  }
  return -Math.floor(-numerator / denominator);
}

module.exports = {
  MAX_DATASETS,
  MAX_OBSERVATIONS,
  ERR_SYNTAX,
  ERR_UNKNOWN,
  ERR_BAD_ARG,
  ERR_RANGE,
  ERR_DUP_ID,
  ERR_NO_ID,
  ERR_EMPTY,
  ERR_LIMIT,
  createDataset,
  countObservations,
  distinctCount,
  cloneDataset,
  truncDiv,
};
