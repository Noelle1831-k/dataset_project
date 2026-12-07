"use strict";

const { CELLS } = require("./store");
const { candidateValues } = require("./query");

function rankedEmpties(cells) {
  const entries = [];
  for (let idx = 0; idx < CELLS; idx += 1) {
    if (cells[idx] === 0) {
      const values = candidateValues(cells, idx);
      entries.push({ count: values.length, idx, values });
    }
  }
  entries.sort((left, right) => {
    if (left.count !== right.count) {
      return left.count - right.count;
    }
    return left.idx - right.idx;
  });
  return entries;
}

function dfs(grid) {
  const entries = rankedEmpties(grid);
  if (entries.length === 0) {
    return true;
  }
  const best = entries[0];
  if (best.values.length === 0) {
    return false;
  }
  for (const symbol of best.values) {
    grid[best.idx] = symbol;
    if (dfs(grid)) {
      return true;
    }
    grid[best.idx] = 0;
  }
  return false;
}

function solveCells(cells) {
  const grid = cells.slice();
  return dfs(grid) ? grid : null;
}

function bestHint(board) {
  if (!board.ready) {
    return null;
  }
  const solved = solveCells(board.cells);
  if (solved === null) {
    return null;
  }
  const entries = rankedEmpties(board.cells);
  if (entries.length === 0) {
    return null;
  }
  const idx = entries[0].idx;
  return {
    row: Math.floor(idx / 9) + 1,
    col: (idx % 9) + 1,
    symbol: solved[idx],
  };
}

module.exports = {
  rankedEmpties,
  solveCells,
  bestHint,
};
