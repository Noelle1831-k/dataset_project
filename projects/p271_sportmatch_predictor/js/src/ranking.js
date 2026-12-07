"use strict";

const { argCount, parseNonneg } = require("./parser");

function buildRows(store) {
  const rows = [];
  for (const tid of store.teamIds()) {
    const team = store.teams[tid];
    const points = 3 * team.w + team.d;
    const goalDiff = team.gf - team.ga;
    rows.push({ tid: tid, points: points, gd: goalDiff });
  }
  rows.sort((a, b) => {
    if (a.points !== b.points) {
      return b.points - a.points;
    }
    if (a.gd !== b.gd) {
      return b.gd - a.gd;
    }
    if (a.tid < b.tid) {
      return -1;
    }
    if (a.tid > b.tid) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function cmdRank(tokens, store, hist) {
  if (!argCount(tokens, 1)) {
    return ["ERR ARG_COUNT"];
  }
  const limit = parseNonneg(tokens[1]);
  if (limit === null) {
    return ["ERR BAD_INT"];
  }
  const rows = buildRows(store);
  let shown = rows.length;
  if (limit < shown) {
    shown = limit;
  }
  const lines = ["RANK " + shown];
  let pos = 0;
  while (pos < shown) {
    const row = rows[pos];
    lines.push("RANK " + (pos + 1) + " " + row.tid + " " + row.points + " " + row.gd);
    pos += 1;
  }
  return lines;
}

module.exports = { cmdRank, buildRows };
