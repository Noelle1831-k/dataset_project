"use strict";

const domain = require("./domain");

const SORTS = Object.freeze(["score", "troops", "id"]);

function compareIds(left, right) {
  const leftPoints = Array.from(left);
  const rightPoints = Array.from(right);
  const common = Math.min(leftPoints.length, rightPoints.length);
  for (let index = 0; index < common; index += 1) {
    const leftCode = leftPoints[index].codePointAt(0);
    const rightCode = rightPoints[index].codePointAt(0);
    if (leftCode !== rightCode) {
      return leftCode < rightCode ? -1 : 1;
    }
  }
  if (leftPoints.length === rightPoints.length) {
    return 0;
  }
  return leftPoints.length < rightPoints.length ? -1 : 1;
}

function scanActive(items) {
  const result = [];
  for (const kingdom of items) {
    if (kingdom.status === domain.ACTIVE) {
      result.push(kingdom);
    }
  }
  return result;
}

function activeKingdoms(registry) {
  return scanActive(registry.all());
}

function sortRows(rows, sort) {
  if (sort === "troops") {
    rows.sort(
      (left, right) =>
        right.troops - left.troops || compareIds(left.kid, right.kid)
    );
  } else if (sort === "id") {
    rows.sort((left, right) => compareIds(left.kid, right.kid));
  } else {
    rows.sort(
      (left, right) =>
        domain.score(right) - domain.score(left) ||
        compareIds(left.kid, right.kid)
    );
  }
  return rows;
}

function leaderboard(registry, sort, limit) {
  const rows = activeKingdoms(registry);
  sortRows(rows, sort);
  return { count: rows.length, rows: rows.slice(0, limit) };
}

module.exports = {
  SORTS,
  compareIds,
  scanActive,
  activeKingdoms,
  sortRows,
  leaderboard,
};
