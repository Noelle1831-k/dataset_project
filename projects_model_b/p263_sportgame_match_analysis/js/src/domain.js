"use strict";

const STATUS_PENDING = "pending";
const STATUS_RECORDED = "recorded";
const METRIC_FIELDS = ["goals", "assists", "minutes"];
const FIELD_LIMITS = { goals: 99, assists: 99, minutes: 999 };
const FIELD_WEIGHTS = { goals: 400, assists: 250, minutes: 5 };
const VERDICT_ELITE = 20000;
const VERDICT_STRONG = 12000;
const VERDICT_SOLID = 6000;

function buildMatch(matchId, sport, home, away) {
  return {
    id: matchId, sport, home, away, status: STATUS_PENDING,
    goals: null, assists: null, minutes: null,
  };
}

function copyMatch(match) {
  return Object.assign({}, match);
}

function isRecorded(match) {
  return match.status === STATUS_RECORDED;
}

function performanceScore(match) {
  if (!isRecorded(match)) {
    return 0;
  }
  let total = 0;
  for (const field of METRIC_FIELDS) {
    total += match[field] * FIELD_WEIGHTS[field];
  }
  return total;
}

function verdictFor(score, status) {
  if (status !== STATUS_RECORDED) {
    return "PENDING";
  }
  if (score >= VERDICT_ELITE) {
    return "ELITE";
  }
  if (score >= VERDICT_STRONG) {
    return "STRONG";
  }
  if (score >= VERDICT_SOLID) {
    return "SOLID";
  }
  return "DEVELOPING";
}

function fieldValue(match, field) {
  if (!isRecorded(match)) {
    return -1;
  }
  return match[field];
}

function applyMetric(match, field, value) {
  match[field] = value;
  const complete = METRIC_FIELDS.every((name) => match[name] !== null);
  if (complete) {
    match.status = STATUS_RECORDED;
  }
}

function renderMetric(match, field) {
  if (!isRecorded(match)) {
    return "-";
  }
  return String(match[field]);
}

function renderScore(match) {
  if (!isRecorded(match)) {
    return "-";
  }
  return String(performanceScore(match));
}

module.exports = {
  STATUS_PENDING, STATUS_RECORDED, METRIC_FIELDS, FIELD_LIMITS, FIELD_WEIGHTS,
  VERDICT_ELITE, VERDICT_STRONG, VERDICT_SOLID,
  buildMatch, copyMatch, isRecorded, performanceScore, verdictFor,
  fieldValue, applyMetric, renderMetric, renderScore,
};
