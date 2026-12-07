"use strict";

const store = require("./store");

function adjacent(left, right) {
  const difference = Math.abs(left - right);
  if (difference === 1) {
    return true;
  }
  return (left === 1 && right === store.MAX_SLOTS) ||
    (right === 1 && left === store.MAX_SLOTS);
}

function scoreOf(town, item) {
  const info = store.typeInfo(item.type);
  let score = info.score + item.level * 10;
  for (const other of town.buildings) {
    if (other.id === item.id || other.type !== "park") {
      continue;
    }
    if (adjacent(item.slot, other.slot)) {
      score += 8;
    }
  }
  return score;
}

function rankRows(town, limit) {
  const rows = town.buildings.map((item) => ({
    id: item.id, score: scoreOf(town, item),
  }));
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.id - right.id;
  });
  return rows.slice(0, Math.min(limit, rows.length));
}

function bestScore(town) {
  const rows = rankRows(town, 1);
  return rows.length > 0 ? rows[0].score : 0;
}

module.exports = { adjacent, scoreOf, rankRows, bestScore };
