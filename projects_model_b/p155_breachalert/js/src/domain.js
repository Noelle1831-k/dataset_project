"use strict";
// Domain constants, finding construction, scoring, and lifecycle policy.

const CATEGORIES = ["AUTH", "NETWORK", "DATA", "MALWARE", "PRIVILEGE"];
const STATUS_OPEN = "OPEN";
const STATUS_TRIAGED = "TRIAGED";
const STATUS_RESOLVED = "RESOLVED";
const STATUS_SUPPRESSED = "SUPPRESSED";
const STATUSES = [STATUS_OPEN, STATUS_TRIAGED, STATUS_RESOLVED, STATUS_SUPPRESSED];

function computeScore(severity, confidence) {
  return severity * 1000 + Math.floor(confidence / 20);
}

function alertActive(severity, confidence) {
  return severity >= 4 && confidence >= 8000 ? 1 : 0;
}

function validCategory(category) {
  return CATEGORIES.includes(category);
}

function validStatus(status) {
  return STATUSES.includes(status);
}

function validTransition(oldStatus, newStatus) {
  const allowed = {
    OPEN: [STATUS_OPEN, STATUS_TRIAGED, STATUS_SUPPRESSED],
    TRIAGED: [STATUS_TRIAGED, STATUS_RESOLVED, STATUS_SUPPRESSED],
    RESOLVED: [STATUS_RESOLVED],
    SUPPRESSED: [STATUS_SUPPRESSED],
  };
  const targets = allowed[oldStatus];
  return targets !== undefined && targets.includes(newStatus);
}

function buildFinding(ident, asset, category, severity, confidence) {
  const score = computeScore(severity, confidence);
  return {
    ident, asset, category, severity, confidence,
    status: STATUS_OPEN,
    score,
    alert: alertActive(severity, confidence),
    seq: 0,
  };
}

function copyFinding(finding) {
  return Object.assign({}, finding);
}

module.exports = {
  CATEGORIES,
  STATUS_OPEN,
  STATUS_TRIAGED,
  STATUS_RESOLVED,
  STATUS_SUPPRESSED,
  STATUSES,
  computeScore,
  alertActive,
  validCategory,
  validStatus,
  validTransition,
  buildFinding,
  copyFinding,
};
