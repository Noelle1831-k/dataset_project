"use strict";

const { parseInteger, MAX_K, ROOT_MIN, ROOT_MAX } = require("./parser");
const { filterByRoot } = require("./query");

function scaleScore(scale) {
  const degrees = scale.pattern.length;
  const span = scale.pattern[scale.pattern.length - 1];
  return Math.floor((degrees * 1000) / (span + 1));
}

function rankScales(scales, limit) {
  const rows = [];
  for (const scale of scales) {
    const score = scaleScore(scale);
    rows.push([-score, scale.pattern[scale.pattern.length - 1], scale.scaleId, score]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) {
      return left[0] - right[0];
    }
    if (left[1] !== right[1]) {
      return left[1] - right[1];
    }
    if (left[2] < right[2]) {
      return -1;
    }
    if (left[2] > right[2]) {
      return 1;
    }
    return 0;
  });
  return rows.slice(0, limit);
}

function cmdRank(store, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return "ERR ARG";
  }
  const limit = parseInteger(tokens[1]);
  if (limit === null) {
    return "ERR ARG";
  }
  if (limit < 1 || limit > MAX_K) {
    return "ERR ARG";
  }
  let root = null;
  if (tokens.length === 3) {
    const value = parseInteger(tokens[2]);
    if (value === null) {
      return "ERR ARG";
    }
    if (value < ROOT_MIN || value > ROOT_MAX) {
      return "ERR ARG";
    }
    root = value;
  }
  const candidates = filterByRoot(store.allSorted(), root);
  const rows = rankScales(candidates, limit);
  const pieces = ["RANK", String(rows.length)];
  for (const row of rows) {
    pieces.push(row[2] + ":" + String(row[3]));
  }
  return pieces.join(" ");
}

module.exports = { scaleScore, rankScales, cmdRank };
