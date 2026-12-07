"use strict";

const history = require("./history");
const store = require("./store");

function computeStats(engine) {
  const total = engine.order.length;
  let placed = 0;
  const kindCounts = { S: 0, T: 0, C: 0 };
  let cellSum = 0;
  for (let index = 0; index < engine.order.length; index += 1) {
    const piece = engine.pieces.get(engine.order[index]);
    kindCounts[piece.kind] += 1;
    cellSum += piece.cells.length;
    if (piece.placed) {
      placed += 1;
    }
  }
  const target = store.targetCount(engine);
  const covered = store.coveredCount(engine);
  let coverage = 0;
  if (target > 0) {
    coverage = Math.floor(covered * 10000 / target);
  }
  let meanCells = 0;
  if (total > 0) {
    meanCells = Math.floor(cellSum / total);
  }
  return {
    pieces: total,
    placed,
    remaining: total - placed,
    target,
    covered,
    coverage,
    history: history.historyDepth(engine),
    S: kindCounts.S,
    T: kindCounts.T,
    C: kindCounts.C,
    meanCells,
  };
}

function formatStats(stats) {
  let text = "STATS pieces=" + stats.pieces;
  text += " placed=" + stats.placed;
  text += " remaining=" + stats.remaining;
  text += " target=" + stats.target;
  text += " covered=" + stats.covered;
  text += " coverage=" + stats.coverage;
  text += " history=" + stats.history;
  text += " S=" + stats.S;
  text += " T=" + stats.T;
  text += " C=" + stats.C;
  text += " mean_cells=" + stats.meanCells;
  return text;
}

module.exports = { computeStats, formatStats };
