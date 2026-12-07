"use strict";

const { isValidId } = require("./parser");

function summarize(dataset) {
  const counts = dataset.tokenCounts();
  const total = dataset.total();
  const unique = counts.size;
  const names = Array.from(counts.keys()).sort((left, right) => {
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  });
  let best = "-";
  let bestCount = 0;
  for (const token of names) {
    const count = counts.get(token);
    if (count > bestCount) {
      best = token;
      bestCount = count;
    }
  }
  return [total, unique, best];
}

function doGet(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const dsId = args[0];
  if (!isValidId(dsId)) {
    return ["ERR ARG"];
  }
  const dataset = store.get(dsId);
  if (dataset === undefined) {
    return ["ERR NOENT"];
  }
  const info = summarize(dataset);
  return ["DATASET " + dsId + " " + info[0] + " " + info[1] + " " + info[2]];
}

function doList(store, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const lines = ["COUNT " + store.count()];
  for (const dsId of store.sortedIds()) {
    const info = summarize(store.get(dsId));
    lines.push("ITEM " + dsId + " " + info[0] + " " + info[1]);
  }
  return lines;
}

module.exports = { summarize, doGet, doList };
