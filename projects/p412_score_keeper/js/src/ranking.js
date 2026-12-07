"use strict";

const parser = require("./parser");
const store = require("./store");

function buildRows(state) {
  const rows = [];
  for (const side of [store.HOME, store.AWAY]) {
    rows.push([store.teamName(state, side), store.teamScore(state, side), store.teamEvents(state, side)]);
  }
  return rows;
}

function compareRows(left, right) {
  if (left[1] !== right[1]) {
    return right[1] - left[1];
  }
  if (left[2] !== right[2]) {
    return right[2] - left[2];
  }
  const leftName = left[0].toUpperCase();
  const rightName = right[0].toUpperCase();
  if (leftName < rightName) {
    return -1;
  }
  if (leftName > rightName) {
    return 1;
  }
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  return 0;
}

function rankRows(rows, topK) {
  const ordered = rows.slice().sort(compareRows);
  if (topK < ordered.length) {
    return ordered.slice(0, topK);
  }
  return ordered;
}

function handleRank(state, args) {
  if (!state.active) {
    return ["ERR STATE"];
  }
  if (args.length > 1) {
    return ["ERR RANK_ARGS"];
  }
  let topK = 2;
  if (args.length === 1) {
    const parsed = parser.parseBounded(args[0], 1, 64);
    if (parsed === null) {
      return ["ERR RANK_RANGE"];
    }
    topK = parsed;
  }
  const ordered = rankRows(buildRows(state), topK);
  const lines = ["OK RANK n=" + ordered.length];
  let position = 1;
  for (const row of ordered) {
    lines.push("ROW " + position + " " + row[0] + " " + row[1] + " " + row[2]);
    position += 1;
  }
  return lines;
}

module.exports = { buildRows, compareRows, rankRows, handleRank };
