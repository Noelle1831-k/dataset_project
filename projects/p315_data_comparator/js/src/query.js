"use strict";

const { getSet, rowIds } = require("./store");
const { absInt, colDelta, rowOverlap } = require("./analytics");
const { parseInteger } = require("./parser");

function compareSets(a, b) {
  const overlap = rowOverlap(a, b);
  const detail = [];
  let totalDiffs = 0;
  let totalDelta = 0;
  for (let col = 1; col <= a.cols; col += 1) {
    const agg = colDelta(a, b, col, overlap.common);
    if (agg.diffs > 0) {
      detail.push({ col, diffs: agg.diffs, delta: agg.delta, max: agg.peak });
    }
    totalDiffs += agg.diffs;
    totalDelta += agg.delta;
  }
  return {
    common: overlap.common.length, missA: overlap.missA,
    missB: overlap.missB, cols: a.cols, diffs: totalDiffs,
    delta: totalDelta, detail,
  };
}

function columnDiffs(a, b, col) {
  const overlap = rowOverlap(a, b);
  const rows = [];
  let delta = 0;
  for (const rid of overlap.common) {
    const va = a.rows[String(rid)][col - 1];
    const vb = b.rows[String(rid)][col - 1];
    const dist = absInt(va - vb);
    if (dist === 0) {
      continue;
    }
    rows.push({ row: rid, d: dist, a: va, b: vb });
    delta += dist;
  }
  return { col, rows, delta, missA: overlap.missA, missB: overlap.missB };
}

function resolvePair(store, args, needCol) {
  const want = needCol ? 3 : 2;
  if (args.length !== want) {
    return { err: "ARGS", a: null, b: null };
  }
  const a = getSet(store, args[0]);
  if (a === null) {
    return { err: "NOENT", a: null, b: null };
  }
  const b = getSet(store, args[1]);
  if (b === null) {
    return { err: "NOENT", a: null, b: null };
  }
  if (a.cols !== b.cols) {
    return { err: "COLS", a: null, b: null };
  }
  return { err: null, a, b };
}

function cmdCompare(store, args) {
  const pair = resolvePair(store, args, false);
  if (pair.err !== null) {
    return { err: pair.err, info: null };
  }
  return { err: null, info: compareSets(pair.a, pair.b) };
}

function cmdDiffs(store, args) {
  const pair = resolvePair(store, args, true);
  if (pair.err !== null) {
    return { err: pair.err, info: null };
  }
  const col = parseInteger(args[2]);
  if (col === null) {
    return { err: "ARGS", info: null };
  }
  if (col < 1 || col > pair.a.cols) {
    return { err: "RANGE", info: null };
  }
  return { err: null, info: columnDiffs(pair.a, pair.b, col) };
}

function cmdDump(store, args) {
  if (args.length !== 1) {
    return { err: "ARGS", info: null };
  }
  const ds = getSet(store, args[0]);
  if (ds === null) {
    return { err: "NOENT", info: null };
  }
  const rows = rowIds(ds).map((rid) => ({ row: rid, v: ds.rows[String(rid)].slice() }));
  return { err: null, info: { name: ds.name, cols: ds.cols, rows } };
}

module.exports = { compareSets, columnDiffs, resolvePair, cmdCompare, cmdDiffs, cmdDump };
