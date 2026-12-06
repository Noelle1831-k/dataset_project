"use strict";

// Aggregations: column statistics and grouped rollups with exact integers.

const { ERR, fail } = require("./parser");

const AGGS = ["sum", "avg", "min", "max", "count"];

function truncDiv(total, count) {
  if (count === 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(total) / count);
  return total < 0 ? -magnitude : magnitude;
}

function columnStats(table, idx) {
  const ids = table.rowIds();
  let count = 0;
  let total = 0;
  let low = 0;
  let high = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const value = table.values(ids[i])[idx];
    if (count === 0) {
      low = value;
      high = value;
    } else if (value < low) {
      low = value;
    } else if (value > high) {
      high = value;
    }
    count += 1;
    total += value;
  }
  const mean = truncDiv(total, count);
  return { count: count, total: total, min: low, max: high, mean: mean };
}

function handleStats(store, hist, args) {
  if (args.length !== 2) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const idx = table.colIndex(args[1]);
  if (idx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  const stats = columnStats(table, idx);
  console.log("STATS " + String(stats.count) + " " + String(stats.total) + " " +
    String(stats.min) + " " + String(stats.max) + " " + String(stats.mean));
}

function selectAgg(bucket, agg) {
  if (agg === "sum") {
    return bucket.sum;
  }
  if (agg === "avg") {
    return truncDiv(bucket.sum, bucket.count);
  }
  if (agg === "min") {
    return bucket.min;
  }
  if (agg === "max") {
    return bucket.max;
  }
  return bucket.count;
}

function groupRows(table, gidx, vidx, agg) {
  const buckets = {};
  const ids = table.rowIds();
  for (let i = 0; i < ids.length; i += 1) {
    const values = table.values(ids[i]);
    const key = values[gidx];
    const value = values[vidx];
    const slot = String(key);
    if (buckets[slot] === undefined) {
      buckets[slot] = { count: 0, sum: 0, min: value, max: value, key: key };
    }
    const bucket = buckets[slot];
    bucket.count += 1;
    bucket.sum += value;
    if (value < bucket.min) {
      bucket.min = value;
    }
    if (value > bucket.max) {
      bucket.max = value;
    }
  }
  const keys = Object.keys(buckets).map((slot) => buckets[slot].key);
  keys.sort((a, b) => a - b);
  const result = [];
  for (let i = 0; i < keys.length; i += 1) {
    const bucket = buckets[String(keys[i])];
    result.push({ key: keys[i], value: selectAgg(bucket, agg) });
  }
  return result;
}

function handleGroup(store, hist, args) {
  if (args.length !== 4) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const gidx = table.colIndex(args[1]);
  if (gidx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  const vidx = table.colIndex(args[2]);
  if (vidx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  if (!AGGS.includes(args[3])) {
    fail(ERR.BAD_AGG);
    return;
  }
  const rows = groupRows(table, gidx, vidx, args[3]);
  for (let i = 0; i < rows.length; i += 1) {
    console.log("GROUP " + String(rows[i].key) + " " + String(rows[i].value));
  }
  console.log("END " + String(rows.length));
}

module.exports = { AGGS, truncDiv, columnStats, selectAgg, groupRows, handleStats, handleGroup };
