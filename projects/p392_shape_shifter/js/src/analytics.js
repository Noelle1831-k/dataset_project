"use strict";

const { coverageCounts } = require("./query");
const { rankPieces } = require("./ranking");

function computeStats(game) {
  const counts = coverageCounts(game);
  const target = counts.target;
  let completionBps = 0;
  if (target > 0) {
    completionBps = Math.floor(counts.covered * 10000 / target);
  }
  const score = counts.covered * 100 - counts.off * 30 + counts.placed * 5;
  return {
    target,
    covered: counts.covered,
    off: counts.off,
    area: counts.area,
    placed: counts.placed,
    completionBps,
    score,
  };
}

function statsLines(game) {
  const stats = computeStats(game);
  const lines = ["STATS placed=" + stats.placed + " target=" + stats.target +
    " covered=" + stats.covered + " off=" + stats.off +
    " area=" + stats.area + " completion_bps=" + stats.completionBps +
    " score=" + stats.score];
  const ranked = rankPieces(game, 5);
  if (ranked.length === 0) {
    lines.push("TOP none");
  } else {
    for (const item of ranked) {
      lines.push("TOP id=" + item.id + " score=" + item.score +
        " hit=" + item.hit + " off=" + item.off);
    }
  }
  return lines;
}

function completionLabel(game) {
  const stats = computeStats(game);
  if (stats.target === 0) {
    return "EMPTY_TARGET";
  }
  if (stats.covered === stats.target && stats.off === 0) {
    return "COMPLETE";
  }
  if (stats.completionBps >= 7500) {
    return "NEAR";
  }
  return "PARTIAL";
}

module.exports = {
  computeStats,
  statsLines,
  completionLabel,
};
