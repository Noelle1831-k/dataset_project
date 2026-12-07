"use strict";

const { isValidId, parseUint, parseMetric } = require("./parser");
const { simScore } = require("./analytics");

function compareRows(left, right) {
  if (left.neg !== right.neg) {
    return left.neg - right.neg;
  }
  if (left.dsId < right.dsId) {
    return -1;
  }
  if (left.dsId > right.dsId) {
    return 1;
  }
  return 0;
}

function nearest(store, dsId, limit, metric) {
  const source = store.get(dsId);
  const rows = [];
  for (const otherId of store.sortedIds()) {
    if (otherId === dsId) {
      continue;
    }
    const score = simScore(source, store.get(otherId), metric);
    rows.push({ neg: -score, dsId: otherId, score });
  }
  rows.sort(compareRows);
  const count = Math.min(limit, rows.length);
  const lines = ["NEAR " + count];
  for (let index = 0; index < count; index += 1) {
    const row = rows[index];
    lines.push("RANK " + (index + 1) + " " + row.dsId + " " + row.score);
  }
  return lines;
}

function doNear(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const dsId = args[0];
  if (!isValidId(dsId)) {
    return ["ERR ARG"];
  }
  const limit = parseUint(args[1]);
  if (limit === null || limit < 1 || limit > 64) {
    return ["ERR ARG"];
  }
  const metric = parseMetric(args[2]);
  if (metric === null) {
    return ["ERR ARG"];
  }
  if (store.get(dsId) === undefined) {
    return ["ERR NOENT"];
  }
  return nearest(store, dsId, limit, metric);
}

module.exports = { compareRows, nearest, doNear };
