"use strict";

const { parseIntToken } = require("./parser");

function rankCompare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.aid < right.aid) {
    return -1;
  }
  return left.aid > right.aid ? 1 : 0;
}

function applyTop(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  let limit = parseIntToken(args[0]);
  if (limit === null) {
    return ["ERR ARG"];
  }
  if (limit < 1 || limit > 1000) {
    return ["ERR RANGE"];
  }
  const pool = store.activeAlerts();
  pool.sort(rankCompare);
  if (limit > pool.length) {
    limit = pool.length;
  }
  const lines = ["TOP " + limit];
  let rank = 0;
  while (rank < limit) {
    const alert = pool[rank];
    rank += 1;
    lines.push("RANK " + rank + " " + alert.aid + " " + alert.score);
  }
  return lines;
}

module.exports = { applyTop };
