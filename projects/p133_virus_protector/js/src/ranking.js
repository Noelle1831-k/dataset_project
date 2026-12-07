"use strict";

function severityKey(threat) {
  return threat.severity;
}

function sizeKey(threat) {
  return threat.size;
}

function compareId(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function compareThreats(left, right) {
  if (severityKey(left) !== severityKey(right)) {
    return severityKey(right) - severityKey(left);
  }
  if (sizeKey(left) !== sizeKey(right)) {
    return sizeKey(right) - sizeKey(left);
  }
  return compareId(left, right);
}

function rankThreats(records) {
  return records.slice().sort(compareThreats);
}

function topK(records, limit) {
  if (limit <= 0) {
    return [];
  }
  return rankThreats(records).slice(0, limit);
}

module.exports = { severityKey, sizeKey, compareThreats, rankThreats, topK };
