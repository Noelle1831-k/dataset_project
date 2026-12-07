"use strict";

// Integer scoring, statistical rollups and canonical line formatters.

const {
  densityBonus,
  spreadOf,
  medianOf,
  CLASS_ELITE,
  CLASS_NOMINAL,
  CLASS_SPARSE,
} = require("./domain");

const SCORE_CAP = 10000;
const STABILITY_UNIT = 60;
const ACTIVITY_UNIT = 700;
const ALERT_THRESHOLD = 7000;
const ELITE_THRESHOLD = 8000;
const P90_PERCENT = 90;

function stabilityScore(session) {
  let penalty = spreadOf(session) * STABILITY_UNIT;
  if (penalty > SCORE_CAP) {
    penalty = SCORE_CAP;
  }
  return SCORE_CAP - penalty;
}

function activityScore(session) {
  let raw = session.trials.length * ACTIVITY_UNIT + densityBonus(session.trials.length);
  if (raw > SCORE_CAP) {
    raw = SCORE_CAP;
  }
  return raw;
}

function scoreSession(session) {
  const total = session.calibration + stabilityScore(session) + activityScore(session);
  return Math.floor(total / 3);
}

function alertClass(session) {
  if (session.trials.length === 0) {
    return CLASS_SPARSE;
  }
  if (scoreSession(session) >= ELITE_THRESHOLD) {
    return CLASS_ELITE;
  }
  return CLASS_NOMINAL;
}

function percentileIndex(count, percent) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(((count - 1) * percent) / 100);
}

function rollup(registry) {
  const scores = registry.sessions().map((session) => scoreSession(session));
  const ordered = scores.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  const stats = {
    sessions: count,
    trials: registry.totalTrials(),
    outliers: registry.totalOutliers(),
    mean: 0,
    median: 0,
    p90: 0,
  };
  if (count > 0) {
    stats.mean = Math.floor(total / count);
    stats.median = ordered[Math.floor((count - 1) / 2)];
    stats.p90 = ordered[percentileIndex(count, P90_PERCENT)];
  }
  return stats;
}

function formatScanRow(session) {
  return "S " + session.sid + " " + session.domain + " " +
    scoreSession(session) + " " + medianOf(session) +
    " " + session.trials.length;
}

function formatRankRow(position, session) {
  return "R " + String(position) + " " + session.sid + " " +
    scoreSession(session) + " " + String(session.calibration);
}

function formatStats(registry) {
  const stats = rollup(registry);
  const counts = registry.countsByDomain();
  return [
    "STATS sessions=" + stats.sessions + " trials=" + stats.trials +
      " mean=" + stats.mean + " median=" + stats.median +
      " p90=" + stats.p90 + " outliers=" + stats.outliers,
    "DOMAIN physics=" + counts.physics + " chemistry=" + counts.chemistry +
      " biology=" + counts.biology,
  ];
}

module.exports = {
  SCORE_CAP,
  STABILITY_UNIT,
  ACTIVITY_UNIT,
  ALERT_THRESHOLD,
  ELITE_THRESHOLD,
  stabilityScore,
  activityScore,
  scoreSession,
  alertClass,
  percentileIndex,
  rollup,
  formatScanRow,
  formatRankRow,
  formatStats,
};
