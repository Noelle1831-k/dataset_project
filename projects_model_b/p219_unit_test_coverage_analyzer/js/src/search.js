"use strict";

const { compareIds } = require("./domain");

function filterUnits(units, low, high, wantedStatus) {
  const result = units.filter((unit) => {
    if (unit.bps < low || unit.bps > high) {
      return false;
    }
    if (wantedStatus !== null && unit.status !== wantedStatus) {
      return false;
    }
    return true;
  });
  result.sort(compareIds);
  return result;
}

function topK(units, count) {
  const ordered = units.slice();
  ordered.sort((left, right) => {
    if (left.bps !== right.bps) {
      return right.bps - left.bps;
    }
    return compareIds(left, right);
  });
  return ordered.slice(0, count);
}

function rankKey(unit) {
  return [-unit.bps, unit.id];
}

function findByPath(units, path) {
  const matches = units.filter((unit) => unit.path === path);
  if (matches.length === 0) {
    return null;
  }
  matches.sort(compareIds);
  return matches[0];
}

module.exports = { filterUnits, topK, rankKey, findByPath };
