"use strict";

const { isOutlier } = require("./domain");

function renderRow(animal) {
  return "ROW id=" + animal.ident + " species=" + animal.species +
    " habitat=" + animal.habitat + " status=" + animal.status +
    " wellness=" + animal.wellness + " health=" + animal.health +
    " score=" + (animal.wellness * 10 + animal.health);
}

function meanWellness(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function medianWellness(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * 90) / 100);
  return ordered[index];
}

function summarize(registry) {
  const animals = registry.all();
  const values = animals.map((animal) => animal.wellness);
  const mean = meanWellness(values);
  let outliers = 0;
  for (let index = 0; index < values.length; index += 1) {
    if (isOutlier(values[index], mean)) {
      outliers += 1;
    }
  }
  const total = animals.length;
  const conservation = total === 0
    ? 0 : Math.floor((registry.releasedCount() * 10000) / total);
  return "OK STATS total=" + total + " active=" + registry.activeCount() +
    " released=" + registry.releasedCount() + " mean=" + mean +
    " median=" + medianWellness(values) + " p90=" + percentile90(values) +
    " outliers=" + outliers + " conservation=" + conservation;
}

module.exports = { renderRow, meanWellness, medianWellness, percentile90, summarize };
