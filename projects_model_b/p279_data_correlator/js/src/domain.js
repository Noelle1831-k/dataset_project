"use strict";

const GROUPS = ["X", "Y", "Z"];
const METHODS = ["pearson", "spearman"];
const MAX_SAMPLES = 64;
const VALUE_LOW = -1000;
const VALUE_HIGH = 1000;

function createSeries(ident, name, group) {
  return { ident, name, group, samples: [] };
}

function appendSample(series, value) {
  series.samples.push(value);
  return series.samples.length;
}

function replaceSample(series, index, value) {
  series.samples[index] = value;
  return series.samples[index];
}

function cloneSeries(series) {
  return {
    ident: series.ident,
    name: series.name,
    group: series.group,
    samples: series.samples.slice(),
  };
}

function buildSeries(ident, name, group) {
  if (!GROUPS.includes(group)) {
    throw new Error("invalid group");
  }
  return createSeries(ident, name, group);
}

function classifyStrength(basisPoints) {
  const magnitude = Math.abs(basisPoints);
  if (magnitude === 0) {
    return "none";
  }
  if (magnitude < 3000) {
    return "weak";
  }
  if (magnitude < 7000) {
    return "moderate";
  }
  return "strong";
}

function coefficientDirection(basisPoints) {
  if (basisPoints > 0) {
    return "positive";
  }
  if (basisPoints < 0) {
    return "negative";
  }
  return "none";
}

function isEligiblePair(left, right) {
  return Math.min(left.samples.length, right.samples.length) >= 3;
}

function snapshotPayload(seriesList) {
  return seriesList.map((item) => cloneSeries(item));
}

module.exports = {
  GROUPS,
  METHODS,
  MAX_SAMPLES,
  VALUE_LOW,
  VALUE_HIGH,
  createSeries,
  appendSample,
  replaceSample,
  cloneSeries,
  buildSeries,
  classifyStrength,
  coefficientDirection,
  isEligiblePair,
  snapshotPayload,
};
