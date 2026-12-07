"use strict";
// Symbol set, immutable difficulty layouts and cell construction.
const EMPTY = 0;
const SIZE = 9;
const BOX = 3;
const SYMBOLS = [1, 2, 3, 4, 5, 6, 7, 8, 9];
const DIFFICULTY_GRIDS = {
  EASY: ["530070000", "600195000", "098000060", "800060003", "400803001",
         "700020006", "060000280", "000419005", "000080079"],
  MEDIUM: ["000260701", "680070090", "190004500", "820100040", "004602900",
           "050003028", "009300074", "040050036", "703018000"],
  HARD: ["000000907", "000420180", "000705026", "800904000", "040000000",
         "000038000", "000600000", "000000000", "000000000"],
};

function indexOf(row, col) { return (row - 1) * SIZE + (col - 1); }
function boxOf(row, col) { return Math.floor((row - 1) / BOX) * BOX + Math.floor((col - 1) / BOX); }
function inBounds(row, col) { return row >= 1 && row <= SIZE && col >= 1 && col <= SIZE; }
function validSymbol(value) { return value >= 1 && value <= SIZE; }

function buildCells(difficulty) {
  const rows = DIFFICULTY_GRIDS[difficulty];
  const cells = [];
  for (let row = 1; row <= SIZE; row += 1) {
    for (let col = 1; col <= SIZE; col += 1) {
      const value = parseInt(rows[row - 1][col - 1], 10);
      cells.push({ row, col, value, given: value !== EMPTY });
    }
  }
  return cells;
}

module.exports = { EMPTY, SIZE, BOX, SYMBOLS, DIFFICULTY_GRIDS, indexOf, boxOf,
  inBounds, validSymbol, buildCells };
