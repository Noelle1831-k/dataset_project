"use strict";

const { isEligiblePair } = require("./domain");
const { makeError } = require("./lexer");
const { correlateBasis, metricsError } = require("./metrics");

function eligibleCandidates(repository, anchor, group) {
  const result = [];
  for (const item of repository.allSeries()) {
    if (item.ident === anchor.ident) {
      continue;
    }
    if (group !== undefined && item.group !== group) {
      continue;
    }
    if (!isEligiblePair(anchor, item)) {
      continue;
    }
    result.push(item);
  }
  return result;
}

function compareRows(left, right) {
  const leftKey = [-Math.abs(left.coeff), -left.coeff, left.ident];
  const rightKey = [-Math.abs(right.coeff), -right.coeff, right.ident];
  for (let index = 0; index < 3; index += 1) {
    if (leftKey[index] < rightKey[index]) {
      return -1;
    }
    if (leftKey[index] > rightKey[index]) {
      return 1;
    }
  }
  return 0;
}

function rankCandidates(repository, anchor, method, limit, group) {
  const rows = [];
  for (const item of eligibleCandidates(repository, anchor, group)) {
    try {
      const coeff = correlateBasis(anchor.samples, item.samples, method);
      rows.push({ ident: item.ident, coeff });
    } catch (error) {
      if (!error || error.code !== "ZERO_VAR") {
        throw error;
      }
    }
  }
  rows.sort(compareRows);
  if (rows.length === 0) {
    throw makeError("EMPTY", "no rankable candidates");
  }
  return rows.slice(0, limit);
}

function selectPrefix(left, right) {
  const size = Math.min(left.length, right.length);
  return [left.slice(0, size), right.slice(0, size)];
}

function filterByGroup(repository, group) {
  return repository.allSeries().filter((item) => item.group === group);
}

function eligibleCount(repository, anchor) {
  return eligibleCandidates(repository, anchor, undefined).length;
}

module.exports = {
  metricsError,
  eligibleCandidates,
  compareRows,
  rankCandidates,
  selectPrefix,
  filterByGroup,
  eligibleCount,
};
