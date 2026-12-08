"use strict";

const domain = require("./domain");

function meanValue(samples) {
  if (samples.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of samples) {
    total += value;
  }
  return Math.floor(total / samples.length);
}

function medianValue(samples) {
  if (samples.length === 0) {
    return 0;
  }
  const ordered = samples.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90Value(samples) {
  if (samples.length === 0) {
    return 0;
  }
  const ordered = samples.slice().sort((left, right) => left - right);
  let index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function inspectLine(exercise) {
  return "OK INSPECT eid=" + exercise.eid + " mode=" + domain.modeLabel(exercise.mode) +
    " level=" + exercise.level + " seed=" + exercise.seed +
    " attempts=" + exercise.attempts + " correct=" + exercise.correct +
    " accuracy_bp=" + domain.accuracyBp(exercise.correct, exercise.attempts) +
    " streak=" + exercise.streak + " best_streak=" + exercise.bestStreak +
    " latency_total=" + exercise.latencyTotal + " level_ups=" + exercise.levelUps +
    " status=ACTIVE";
}

function itemLine(exercise) {
  return "ITEM eid=" + exercise.eid + " mode=" + domain.modeLabel(exercise.mode) +
    " level=" + exercise.level + " attempts=" + exercise.attempts +
    " accuracy_bp=" + domain.accuracyBp(exercise.correct, exercise.attempts);
}

function rankLine(position, row) {
  return "RANK pos=" + position + " eid=" + row.eid + " value=" + row.value +
    " accuracy_bp=" + row.accuracy + " attempts=" + row.attempts;
}

function reportLine(registry) {
  const attempts = registry.totalAttempts();
  const correct = registry.totalCorrect();
  const samples = registry.latencies;
  return "OK REPORT exercises=" + registry.count() + " attempts=" + attempts +
    " correct=" + correct + " accuracy_bp=" + domain.accuracyBp(correct, attempts) +
    " mean_latency=" + meanValue(samples) + " median_latency=" + medianValue(samples) +
    " p90_latency=" + p90Value(samples);
}

module.exports = { meanValue, medianValue, p90Value, inspectLine, itemLine, rankLine, reportLine };
