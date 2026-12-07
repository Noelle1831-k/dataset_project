"use strict";

const { getSet } = require("./store");
const { absInt, rowOverlap } = require("./analytics");
const { parseInteger } = require("./parser");

function rankByDelta(a, b, col, limit) {
  const overlap = rowOverlap(a, b);
  const items = [];
  for (const rid of overlap.common) {
    const va = a.rows[String(rid)][col - 1];
    const vb = b.rows[String(rid)][col - 1];
    items.push({ row: rid, d: absInt(va - vb), a: va, b: vb });
  }
  items.sort((x, y) => {
    if (x.d !== y.d) {
      return y.d - x.d;
    }
    return x.row - y.row;
  });
  const picked = items.slice(0, limit);
  return {
    col, k: limit, n: picked.length, rows: picked,
    missA: overlap.missA, missB: overlap.missB,
  };
}

function cmdRank(store, args) {
  if (args.length !== 4) {
    return { err: "ARGS", info: null };
  }
  const a = getSet(store, args[0]);
  if (a === null) {
    return { err: "NOENT", info: null };
  }
  const b = getSet(store, args[1]);
  if (b === null) {
    return { err: "NOENT", info: null };
  }
  if (a.cols !== b.cols) {
    return { err: "COLS", info: null };
  }
  const col = parseInteger(args[2]);
  if (col === null) {
    return { err: "ARGS", info: null };
  }
  if (col < 1 || col > a.cols) {
    return { err: "RANGE", info: null };
  }
  const k = parseInteger(args[3]);
  if (k === null) {
    return { err: "ARGS", info: null };
  }
  if (k < 1 || k > 50) {
    return { err: "RANGE", info: null };
  }
  return { err: null, info: rankByDelta(a, b, col, k) };
}

module.exports = { rankByDelta, cmdRank };
