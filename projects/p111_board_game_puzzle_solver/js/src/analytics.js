"use strict";

const query = require("./query");
const ranking = require("./ranking");

class Stats {
  constructor() {
    this.reset();
  }

  reset() {
    this.presses = 0;
    this.sets = 0;
    this.undos = 0;
    this.solves = 0;
  }
}

function energy(board) {
  let total = 0;
  const cells = query.activeCells(board);
  for (const pair of cells) {
    total += (pair[0] + 1) * (pair[1] + 1);
  }
  return total;
}

function evalReport(board) {
  const cells = query.activeCells(board);
  const on = cells.length;
  if (on === 0) {
    return "EVAL on=0 energy=0 solvable=1";
  }
  const solvable = ranking.solveBoard(board) !== null ? 1 : 0;
  return `EVAL on=${on} energy=${energy(board)} solvable=${solvable}`;
}

function statsReport(board, hist, stats) {
  return `STATS presses=${stats.presses} sets=${stats.sets} undos=${stats.undos} solves=${stats.solves} depth=${hist.size()} on=${board.onCount()}`;
}

module.exports = { Stats, energy, evalReport, statsReport };
