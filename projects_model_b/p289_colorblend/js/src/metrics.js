"use strict";

const { strength } = require("./domain");

function meanBp(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianBp(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90Bp(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function evaluateMetrics(values) {
  const mean = meanBp(values);
  let outliers = 0;
  for (const value of values) {
    if (value > mean * 2) outliers += 1;
  }
  return {
    count: values.length,
    mean,
    median: medianBp(values),
    p90: percentile90Bp(values),
    outliers,
  };
}

function renderAggregate(bundle) {
  return `REPORT count=${bundle.count} mean_opacity=${bundle.mean} ` +
    `median_opacity=${bundle.median} p90_opacity=${bundle.p90} ` +
    `outliers=${bundle.outliers}`;
}

function renderEntity(entity, alert) {
  return `REPORT id=${entity.ident} color=${entity.color} opacity=${entity.opacity} ` +
    `position=${entity.position} direction=${entity.direction} ` +
    `strength=${strength(entity)} alert=${alert}`;
}

module.exports = { evaluateMetrics, renderAggregate, renderEntity };
