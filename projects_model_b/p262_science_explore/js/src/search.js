"use strict";

// Predicate filtering, range scans and multi-key leaderboards.

const { medianOf } = require("./domain");
const { scoreSession } = require("./metrics");

const RANK_LIMIT = 20;

function scanCompare(left, right) {
  const byScore = scoreSession(right) - scoreSession(left);
  if (byScore !== 0) {
    return byScore;
  }
  const byMedian = medianOf(right) - medianOf(left);
  if (byMedian !== 0) {
    return byMedian;
  }
  if (left.sid === right.sid) {
    return 0;
  }
  return left.sid < right.sid ? -1 : 1;
}

function rankCompare(left, right) {
  const byScore = scoreSession(right) - scoreSession(left);
  if (byScore !== 0) {
    return byScore;
  }
  const byCalibration = right.calibration - left.calibration;
  if (byCalibration !== 0) {
    return byCalibration;
  }
  if (left.sid === right.sid) {
    return 0;
  }
  return left.sid < right.sid ? -1 : 1;
}

function filterSessions(registry, domain, low, high) {
  const rows = registry.sessions().filter((session) => {
    if (session.domain !== domain) {
      return false;
    }
    const score = scoreSession(session);
    return score >= low && score <= high;
  });
  rows.sort(scanCompare);
  return rows;
}

function leaderboard(registry, limit) {
  if (limit < 1) {
    return [];
  }
  const capped = limit > RANK_LIMIT ? RANK_LIMIT : limit;
  const rows = registry.sessions().slice();
  rows.sort(rankCompare);
  return rows.slice(0, capped);
}

function bestSession(registry, domain) {
  const rows = registry.sessions().filter((session) => {
    return domain === undefined || session.domain === domain;
  });
  if (rows.length === 0) {
    return undefined;
  }
  rows.sort(rankCompare);
  return rows[0];
}

module.exports = { RANK_LIMIT, scanCompare, rankCompare, filterSessions, leaderboard, bestSession };
