"use strict";

const STATUSES = ["OPEN", "MITIGATED", "IGNORED"];

function makeThreat(tid, severity, confidence, source) {
  if (severity < 1 || severity > 5 || confidence < 0 || confidence > 10000) {
    throw new RangeError("range");
  }
  return {
    id: tid,
    severity: severity,
    confidence: confidence,
    source: source,
    status: "OPEN",
    revision: 0
  };
}

function riskOf(threat) {
  return threat.severity * 10000 + threat.confidence;
}

function cloneThreat(threat) {
  return {
    id: threat.id,
    severity: threat.severity,
    confidence: threat.confidence,
    source: threat.source,
    status: threat.status,
    revision: threat.revision
  };
}

function parseStatus(token) {
  const value = token.toUpperCase();
  if (!STATUSES.includes(value)) {
    throw new Error("status");
  }
  return value;
}

function transitionAllowed(oldStatus, newStatus) {
  if (oldStatus === newStatus) {
    return true;
  }
  if (oldStatus === "OPEN") {
    return newStatus === "MITIGATED" || newStatus === "IGNORED";
  }
  if (oldStatus === "MITIGATED" || oldStatus === "IGNORED") {
    return newStatus === "OPEN";
  }
  return false;
}

function shouldAlert(threat) {
  return threat.status === "OPEN" && threat.severity >= 4 && threat.confidence >= 8500;
}

function alertLine(threat) {
  return "ALERT CRITICAL id=" + threat.id + " severity=" + threat.severity +
    " confidence=" + threat.confidence + " risk=" + riskOf(threat);
}

module.exports = {
  STATUSES,
  makeThreat,
  riskOf,
  cloneThreat,
  parseStatus,
  transitionAllowed,
  shouldAlert,
  alertLine
};
