"use strict";

const { riskOf } = require("./domain");

function matches(threat, status, minSeverity, minConfidence, source) {
  if (status !== "ANY" && threat.status !== status) {
    return false;
  }
  if (threat.severity < minSeverity) {
    return false;
  }
  if (threat.confidence < minConfidence) {
    return false;
  }
  if (source !== undefined && threat.source !== source) {
    return false;
  }
  return true;
}

function compareRank(left, right) {
  const leftRisk = riskOf(left);
  const rightRisk = riskOf(right);
  if (leftRisk !== rightRisk) {
    return rightRisk - leftRisk;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function filterRecords(records, options) {
  const hits = records.filter((item) =>
    matches(item, options.status, options.minSeverity, options.minConfidence, options.source));
  hits.sort(compareRank);
  return hits.slice(0, options.limit);
}

function topOpen(records, count) {
  const active = records.filter((item) => item.status === "OPEN");
  active.sort(compareRank);
  return active.slice(0, count);
}

module.exports = { matches, compareRank, filterRecords, topOpen };
