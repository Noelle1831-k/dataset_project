"use strict";

const parser = require("./parser");
const store = require("./store");

function truncDiv(num, den) {
  const quo = Math.floor(Math.abs(num) / den);
  return num < 0 ? -quo : quo;
}

function collectInts(ds) {
  const values = [];
  let nulls = 0;
  for (const row of ds.rows) {
    for (let idx = 0; idx < ds.cols.length; idx += 1) {
      const raw = row.cells[idx];
      if (raw === "NULL") {
        nulls += 1;
      } else if (ds.cols[idx].type === "int") {
        values.push(Number(raw));
      }
    }
  }
  return { values: values, nulls: nulls };
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return truncDiv(ordered[mid - 1] + ordered[mid], 2);
}

function cmdStat(state, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  const picked = collectInts(ds);
  let total = 0;
  let smallest = 0;
  let largest = 0;
  let mean = 0;
  let median = 0;
  if (picked.values.length > 0) {
    total = picked.values.reduce((acc, val) => acc + val, 0);
    smallest = Math.min(...picked.values);
    largest = Math.max(...picked.values);
    mean = truncDiv(total, picked.values.length);
    median = medianOf(picked.values);
  }
  const nrows = ds.rows.length;
  const ncols = ds.cols.length;
  return "OK STAT " + name + " " + nrows + " " + ncols + " " + nrows * ncols +
    " " + picked.nulls + " " + picked.values.length + " " + total + " " + mean +
    " " + median + " " + smallest + " " + largest;
}

module.exports = { truncDiv, collectInts, medianOf, cmdStat };
