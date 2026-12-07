"use strict";
// Indexed cell repository with row, column and box symbol counters.
const { EMPTY, SIZE, SYMBOLS, boxOf, indexOf } = require("./domain");

function createRegistry() {
  const state = { grid: new Array(SIZE * SIZE).fill(EMPTY), givens: new Array(SIZE * SIZE).fill(false),
    rowCounts: [], colCounts: [], boxCounts: [] };

  function adjust(index, value, delta) {
    const row = Math.floor(index / SIZE);
    const col = index % SIZE;
    const box = boxOf(row + 1, col + 1);
    state.rowCounts[row][value] += delta;
    state.colCounts[col][value] += delta;
    state.boxCounts[box][value] += delta;
  }

  function rebuild() {
    state.rowCounts = Array.from({ length: SIZE }, () => new Array(10).fill(0));
    state.colCounts = Array.from({ length: SIZE }, () => new Array(10).fill(0));
    state.boxCounts = Array.from({ length: SIZE }, () => new Array(10).fill(0));
    state.grid.forEach((value, index) => { if (value !== EMPTY) adjust(index, value, 1); });
  }

  function loadCells(cells) {
    state.grid = new Array(SIZE * SIZE).fill(EMPTY);
    state.givens = new Array(SIZE * SIZE).fill(false);
    cells.forEach((cell) => { const index = indexOf(cell.row, cell.col); state.grid[index] = cell.value; state.givens[index] = cell.given; });
    rebuild();
  }

  function restoreGrid(grid) { state.grid = grid.slice(); rebuild(); }
  function assign(row, col, value) { const index = indexOf(row, col); state.grid[index] = value; adjust(index, value, 1); }
  function clearCell(row, col) { const index = indexOf(row, col); const value = state.grid[index]; if (value !== EMPTY) adjust(index, value, -1); state.grid[index] = EMPTY; }
  function valueAt(row, col) { return state.grid[indexOf(row, col)]; }
  function isGiven(row, col) { return state.givens[indexOf(row, col)]; }
  function occupied(row, col) { return valueAt(row, col) !== EMPTY; }
  function wouldConflict(row, col, value) {
    const box = boxOf(row, col);
    return state.rowCounts[row - 1][value] > 0 || state.colCounts[col - 1][value] > 0 || state.boxCounts[box][value] > 0;
  }
  function candidateValues(row, col) { return SYMBOLS.filter((value) => !wouldConflict(row, col, value)); }
  function filled() { return state.grid.filter((value) => value !== EMPTY).length; }
  function conflictUnits() {
    let total = 0;
    const all = state.rowCounts.concat(state.colCounts, state.boxCounts);
    all.forEach((counts) => { SYMBOLS.forEach((value) => { if (counts[value] > 1) total += counts[value] - 1; }); });
    return total;
  }
  return { get grid() { return state.grid; }, loadCells, restoreGrid, assign, clearCell, valueAt,
    isGiven, occupied, wouldConflict, candidateValues, filled, conflictUnits };
}

module.exports = { createRegistry };
