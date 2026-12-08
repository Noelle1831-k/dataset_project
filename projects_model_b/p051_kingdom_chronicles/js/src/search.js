"use strict";

const { scoreOf } = require("./domain");

const KEY_FIELDS = ["score", "troops", "gold"];

class SearchError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function keyValue(kingdom, field) {
  if (field === "score") {
    return scoreOf(kingdom);
  }
  if (field === "troops") {
    return kingdom.troops;
  }
  if (field === "gold") {
    return kingdom.gold;
  }
  throw new SearchError("RANGE");
}

function scanRange(kingdoms, field, low, high) {
  return kingdoms.filter((kingdom) => {
    const value = keyValue(kingdom, field);
    return value >= low && value <= high;
  });
}

function rankOrder(kingdoms, field) {
  return kingdoms.slice().sort((left, right) => {
    const gap = keyValue(right, field) - keyValue(left, field);
    if (gap !== 0) {
      return gap;
    }
    if (left.kid === right.kid) {
      return 0;
    }
    return left.kid < right.kid ? -1 : 1;
  });
}

function leaderboard(registry, field, k, low, high) {
  if (registry.size() === 0) {
    throw new SearchError("EMPTY");
  }
  const pool = scanRange(registry.all(), field, low, high);
  if (pool.length === 0) {
    throw new SearchError("EMPTY");
  }
  const top = rankOrder(pool, field).slice(0, k);
  const lines = [];
  for (let index = 0; index < top.length; index += 1) {
    const kingdom = top[index];
    lines.push("RANK " + (index + 1) + " " + kingdom.kid + " " + kingdom.house +
      " " + keyValue(kingdom, field));
  }
  lines.push("END RANK count=" + top.length);
  return lines;
}

module.exports = {
  KEY_FIELDS,
  SearchError,
  keyValue,
  scanRange,
  rankOrder,
  leaderboard,
};
