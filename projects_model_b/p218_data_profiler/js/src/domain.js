"use strict";

const DEFAULT_GROUP = "default";
const MAX_SAMPLES = 20000;
const METRICS = ["mean", "median", "missing", "range", "outliers"];

function createDataset(ident, name, group) {
  return { ident, name, group: group || DEFAULT_GROUP, values: [] };
}

function cloneDataset(dataset) {
  return {
    ident: dataset.ident,
    name: dataset.name,
    group: dataset.group,
    values: dataset.values.slice(),
  };
}

function applyAppend(dataset, value) {
  if (dataset.values.length >= MAX_SAMPLES) return "LIMIT";
  dataset.values.push(value);
  return null;
}

function applyReplace(dataset, index, value) {
  if (index < 1 || index > dataset.values.length) return "NOT_FOUND";
  dataset.values[index - 1] = value;
  return null;
}

function presentValues(dataset) {
  return dataset.values.filter((value) => value !== null);
}

function metricIsValid(name) {
  return METRICS.includes(name);
}

module.exports = {
  DEFAULT_GROUP,
  MAX_SAMPLES,
  METRICS,
  createDataset,
  cloneDataset,
  applyAppend,
  applyReplace,
  presentValues,
  metricIsValid,
};
