"use strict";

const domain = require("./domain");

function predictValue(neighbors) {
  let total = 0;
  let count = 0;
  for (const item of neighbors) {
    total += item[1];
    count += 1;
  }
  return domain.roundHalfAway(total, count);
}

function maeBasisPoints(totalError, samples) {
  if (samples <= 0) return 0;
  return domain.roundHalfAway(totalError * 10000, samples);
}

function exactRateBp(exact, samples) {
  if (samples <= 0) return 0;
  return domain.roundHalfAway(exact * 10000, samples);
}

function spread(labels) {
  if (labels.length === 0) return 0;
  return Math.max(...labels) - Math.min(...labels);
}

function totalDistance(neighbors) {
  let total = 0;
  for (const item of neighbors) total += item[0];
  return total;
}

function formatRank(position, dataset) {
  return `RANK ${position} id=${dataset.ident} mae_bp=${dataset.maeBp} exact=${dataset.exact} samples=${dataset.rows.length}`;
}

function formatEval(dataset) {
  return `EVAL id=${dataset.ident} mae_bp=${dataset.maeBp} exact=${dataset.exact} samples=${dataset.rows.length}`;
}

function formatPrediction(dataset, value, used, dist) {
  return `PREDICT id=${dataset.ident} value=${value} used=${used} dist=${dist}`;
}

function formatSummary(datasets, evaluated) {
  return `REPORT datasets=${datasets} evaluated=${evaluated}`;
}

function evaluateMetrics(dataset) {
  return {
    maeBp: dataset.maeBp,
    exact: dataset.exact,
    samples: dataset.rows.length,
    exactRateBp: exactRateBp(dataset.exact, dataset.rows.length),
  };
}

module.exports = {
  predictValue,
  maeBasisPoints,
  exactRateBp,
  spread,
  totalDistance,
  formatRank,
  formatEval,
  formatPrediction,
  formatSummary,
  evaluateMetrics,
};
