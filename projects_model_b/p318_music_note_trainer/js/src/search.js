"use strict";

const domain = require("./domain");

const METRIC_ACCURACY = "ACCURACY";
const METRIC_STREAK = "STREAK";
const METRIC_ATTEMPTS = "ATTEMPTS";
const METRIC_NAMES = [METRIC_ACCURACY, METRIC_STREAK, METRIC_ATTEMPTS];

function matches(exercise, mode, minLevel, maxLevel) {
  if (exercise.level < minLevel || exercise.level > maxLevel) {
    return false;
  }
  if (mode === "ALL") {
    return true;
  }
  return exercise.mode === domain.MODE_CODES[mode];
}

function filterExercises(registry, mode, minLevel, maxLevel) {
  const hits = [];
  for (const eid of registry.sortedIds()) {
    const exercise = registry.get(eid);
    if (exercise && matches(exercise, mode, minLevel, maxLevel)) {
      hits.push(exercise);
    }
  }
  return hits;
}

function metricValue(exercise, by) {
  if (by === METRIC_STREAK) {
    return exercise.bestStreak;
  }
  if (by === METRIC_ATTEMPTS) {
    return exercise.attempts;
  }
  return domain.accuracyBp(exercise.correct, exercise.attempts);
}

function leaderboard(registry, k, by) {
  const rows = [];
  for (const eid of registry.sortedIds()) {
    const exercise = registry.get(eid);
    if (!exercise) {
      continue;
    }
    rows.push({
      value: metricValue(exercise, by),
      accuracy: domain.accuracyBp(exercise.correct, exercise.attempts),
      attempts: exercise.attempts,
      eid
    });
  }
  rows.sort((left, right) => {
    if (right.value !== left.value) {
      return right.value - left.value;
    }
    if (right.accuracy !== left.accuracy) {
      return right.accuracy - left.accuracy;
    }
    if (right.attempts !== left.attempts) {
      return right.attempts - left.attempts;
    }
    if (left.eid === right.eid) {
      return 0;
    }
    return left.eid < right.eid ? -1 : 1;
  });
  return rows.slice(0, k);
}

module.exports = { METRIC_NAMES, matches, filterExercises, metricValue, leaderboard };
