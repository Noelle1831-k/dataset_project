"use strict";

const { unitScore } = require("./domain");

function filterUnits(units, role) {
  return units.filter((unit) => role === null || unit.role === role);
}

function rankCompare(left, right) {
  const scoreGap = unitScore(right) - unitScore(left);
  if (scoreGap !== 0) {
    return scoreGap;
  }
  const attackGap = right.atk - left.atk;
  if (attackGap !== 0) {
    return attackGap;
  }
  return left.eid < right.eid ? -1 : (left.eid > right.eid ? 1 : 0);
}

function selectTop(units, limit) {
  if (limit <= 0) {
    return [];
  }
  return units.slice().sort(rankCompare).slice(0, limit);
}

module.exports = { filterUnits, rankCompare, selectTop };
