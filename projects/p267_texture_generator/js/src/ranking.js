"use strict";

const { okLine } = require("./analytics");
const { distinctCount, totals } = require("./store");

function rankingRows(store) {
  const rows = [];
  for (const id of store.ids()) {
    const layer = store.get(id);
    const { low, high, total } = totals(layer);
    rows.push({ total, high, low, id, distinct: distinctCount(layer) });
  }
  return rows;
}

function compareRows(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  if (left.high !== right.high) {
    return right.high - left.high;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankRows(rows, limit) {
  const ordered = rows.slice().sort(compareRows);
  const take = Math.min(limit, ordered.length);
  return { chosen: ordered.slice(0, take), take };
}

function rankLine(store, limit) {
  const { chosen, take } = rankRows(rankingRows(store), limit);
  const parts = [take];
  for (const row of chosen) {
    parts.push(row.id, row.total, row.high, row.distinct);
  }
  return okLine("RANK", parts);
}

module.exports = { rankingRows, compareRows, rankRows, rankLine };
