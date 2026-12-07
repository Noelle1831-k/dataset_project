"use strict";

// Leaderboard ordering with deterministic secondary keys.

const parser = require("./parser");

function compareRows(a, b) {
  if (a.total !== b.total) {
    return a.total - b.total;
  }
  if (a.id !== b.id) {
    return a.id < b.id ? -1 : 1;
  }
  return 0;
}

function collect(garage) {
  const rows = [];
  for (const drv of garage.drivers) {
    if (drv.best_total >= 0) {
      rows.push({ total: drv.best_total, id: drv.id, lap: drv.best_lap });
    }
  }
  rows.sort(compareRows);
  return rows;
}

function doRank(garage, tokens) {
  let limit = 64;
  if (tokens.length === 2) {
    limit = parser.parseInt10(tokens[1], 1, 64);
    if (limit === null) {
      return "ERR BAD_LIMIT";
    }
  } else if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const rows = collect(garage);
  let count = rows.length;
  if (count > limit) {
    count = limit;
  }
  const out = [`RANK ${count}`];
  let pos = 0;
  while (pos < count) {
    const row = rows[pos];
    out.push(`#${pos + 1} ${row.id} ${row.total} ${row.lap}`);
    pos += 1;
  }
  return out.join("\n");
}

function fastest(garage) {
  const rows = collect(garage);
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

module.exports = { collect, doRank, fastest, compareRows };
