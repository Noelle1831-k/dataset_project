"use strict";

const { getSet, rowIds } = require("./store");

function absInt(x) {
  return x < 0 ? -x : x;
}

function truncDiv(num, den) {
  if (den === 0) {
    return 0;
  }
  if (num < 0) {
    return -Math.floor(-num / den);
  }
  return Math.floor(num / den);
}

function rowExists(ds, rid) {
  return Object.prototype.hasOwnProperty.call(ds.rows, String(rid));
}

function rowOverlap(a, b) {
  const common = [];
  let missA = 0;
  let missB = 0;
  for (const rid of rowIds(a)) {
    if (rowExists(b, rid)) {
      common.push(rid);
    } else {
      missA += 1;
    }
  }
  for (const rid of rowIds(b)) {
    if (!rowExists(a, rid)) {
      missB += 1;
    }
  }
  return { common, missA, missB };
}

function colDelta(a, b, col, ids) {
  let diffs = 0;
  let delta = 0;
  let peak = 0;
  for (const rid of ids) {
    const dist = absInt(a.rows[String(rid)][col - 1] - b.rows[String(rid)][col - 1]);
    if (dist === 0) {
      continue;
    }
    diffs += 1;
    delta += dist;
    if (dist > peak) {
      peak = dist;
    }
  }
  return { diffs, delta, peak };
}

function statsOf(ds) {
  const rows = rowIds(ds).length;
  const cells = rows * ds.cols;
  let total = 0;
  let low = 0;
  let high = 0;
  let first = true;
  const seen = new Set();
  for (const rid of rowIds(ds)) {
    for (const val of ds.rows[String(rid)]) {
      if (first) {
        low = val;
        high = val;
        first = false;
      } else if (val < low) {
        low = val;
      } else if (val > high) {
        high = val;
      }
      total += val;
      seen.add(val);
    }
  }
  return {
    rows, cols: ds.cols, cells, sum: total,
    mean: truncDiv(total, cells), min: low, max: high,
    distinct: seen.size,
  };
}

function cmdStats(store, args) {
  if (args.length !== 1) {
    return { err: "ARGS", info: null };
  }
  const ds = getSet(store, args[0]);
  if (ds === null) {
    return { err: "NOENT", info: null };
  }
  return { err: null, info: statsOf(ds) };
}

module.exports = { absInt, truncDiv, rowOverlap, colDelta, statsOf, cmdStats };
