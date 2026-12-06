"use strict";

const { parseInRange } = require("./parser");
const { inkBps, scanLayer, compareId } = require("./query");

function computeScore(layer, metrics) {
  const mean = metrics.count > 0 ? Math.floor(metrics.total / metrics.count) : 0;
  const spread = metrics.high - metrics.low;
  let score = mean * 2;
  score += Math.floor(inkBps(metrics) / 50);
  score += Math.floor(layer.texture / 20);
  score += layer.stroke * 3;
  score += Math.floor(spread / 8);
  score += layer.edits;
  return score;
}

function scoredEntries(store) {
  const entries = [];
  for (const lid of store.layers.keys()) {
    const layer = store.layers.get(lid);
    entries.push({ score: computeScore(layer, scanLayer(layer)), lid });
  }
  return entries;
}

function rank(store, limit) {
  const entries = scoredEntries(store);
  if (entries.length === 0) {
    return ["RANK_EMPTY"];
  }
  entries.sort((a, b) => {
    if (b.score !== a.score) {
      return b.score - a.score;
    }
    return compareId(a.lid, b.lid);
  });
  const lines = [];
  let position = 1;
  for (const entry of entries) {
    if (position > limit) {
      break;
    }
    lines.push("RANK " + position + " " + entry.lid + " " + entry.score);
    position += 1;
  }
  return lines;
}

function handleRank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const limit = parseInRange(args[0], 1, 1000);
  if (limit.code !== null) {
    return ["ERR " + limit.code];
  }
  return rank(store, limit.value);
}

module.exports = {
  computeScore,
  scoredEntries,
  rank,
  handleRank,
};
