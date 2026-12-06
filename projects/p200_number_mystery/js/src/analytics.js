"use strict";

const ranking = require("./ranking");

function stats(store, toks) {
  if (toks.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const total = store.count();
  let solvedCount = 0;
  let openCount = 0;
  for (const level of store.ordered()) {
    if (level.solved) {
      solvedCount += 1;
    } else {
      openCount += 1;
    }
  }
  const totals = store.totals();
  let mean = 0;
  if (total > 0) {
    mean = Math.floor(totals.score / total);
  }
  const best = ranking.bestScore(store);
  const line = "STATS levels=" + total + " solved=" + solvedCount +
    " unsolved=" + openCount + " score=" + totals.score + " mean=" + mean +
    " max=" + best + " hints=" + totals.hints + " attempts=" + totals.attempts;
  return [line];
}

function summaryCounts(store) {
  const total = store.count();
  const solvedCount = store.solved().length;
  return { total: total, solved: solvedCount, unsolved: total - solvedCount };
}

module.exports = { stats, summaryCounts };
