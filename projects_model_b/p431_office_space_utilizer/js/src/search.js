"use strict";

const { BASIS_POINTS, utilizationBps } = require("./domain");
const { LexError, parseInteger } = require("./lexer");

function matches(workspace, criteria) {
  if (criteria.zone !== undefined && workspace.zone !== criteria.zone) {
    return false;
  }
  if (criteria.min_util !== undefined && utilizationBps(workspace) < criteria.min_util) {
    return false;
  }
  if (criteria.max_util !== undefined && utilizationBps(workspace) > criteria.max_util) {
    return false;
  }
  if (criteria.min_seats !== undefined && workspace.seats < criteria.min_seats) {
    return false;
  }
  if (criteria.max_seats !== undefined && workspace.seats > criteria.max_seats) {
    return false;
  }
  return true;
}

function filterWorkspaces(records, criteria) {
  return records
    .filter((workspace) => matches(workspace, criteria))
    .sort((left, right) => {
      if (left.wid < right.wid) return -1;
      if (left.wid > right.wid) return 1;
      return 0;
    });
}

function leaderboard(records, limit) {
  return records.slice().sort((left, right) => {
    const leftUtil = utilizationBps(left);
    const rightUtil = utilizationBps(right);
    if (leftUtil !== rightUtil) return rightUtil - leftUtil;
    if (left.occupied !== right.occupied) return right.occupied - left.occupied;
    if (left.wid < right.wid) return -1;
    if (left.wid > right.wid) return 1;
    return 0;
  }).slice(0, limit);
}

function validateCriteria(fields) {
  const criteria = {};
  for (const [key, value] of Object.entries(fields)) {
    if (key === "zone") {
      criteria.zone = value;
      continue;
    }
    if (key === "min_util" || key === "max_util") {
      criteria[key] = parseInteger(value, 0, BASIS_POINTS);
    } else if (key === "min_seats" || key === "max_seats") {
      criteria[key] = parseInteger(value, 1, 1000);
    } else {
      throw new LexError("BAD_FIELD");
    }
  }
  if (criteria.min_util !== undefined && criteria.max_util !== undefined &&
      criteria.min_util > criteria.max_util) {
    throw new LexError("BAD_INT");
  }
  if (criteria.min_seats !== undefined && criteria.max_seats !== undefined &&
      criteria.min_seats > criteria.max_seats) {
    throw new LexError("BAD_INT");
  }
  return criteria;
}

module.exports = { matches, filterWorkspaces, leaderboard, validateCriteria };
