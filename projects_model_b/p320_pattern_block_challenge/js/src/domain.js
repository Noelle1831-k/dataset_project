"use strict";
// Board geometry, immutable definitions, and entity builders.

const KIND_AREA = Object.freeze({ tri: 1, rhom: 2, trap: 3, hex: 6 });
const BASE_CELLS = Object.freeze({
  tri: [[0, 0]],
  rhom: [[0, 0], [0, 1]],
  trap: [[0, 0], [0, 1], [1, 0]],
  hex: [[0, 0], [0, 1], [0, 2], [1, 0], [1, 1], [1, 2]],
});
const SORT_VALUES = ["id", "area", "kind", "pos"];
const STATUS_VALUES = ["placed", "removed"];

function levelShape(level) {
  const rows = 4 + Math.floor((level - 1) / 3);
  const cols = 4 + ((level - 1) % 3);
  return { rows, cols };
}

function normalize(cells) {
  const minRow = Math.min(...cells.map((cell) => cell[0]));
  const minCol = Math.min(...cells.map((cell) => cell[1]));
  return cells.map((cell) => [cell[0] - minRow, cell[1] - minCol]);
}

function rotateOffsets(kind, rot) {
  let cells = BASE_CELLS[kind].map((cell) => [cell[0], cell[1]]);
  for (let step = 0; step < rot; step += 1) {
    const maxRow = Math.max(...cells.map((cell) => cell[0]));
    cells = normalize(cells.map((cell) => [cell[1], maxRow - cell[0]]));
  }
  return cells;
}

function footprint(kind, rot, row, col) {
  return rotateOffsets(kind, rot).map((cell) => [row + cell[0], col + cell[1]]);
}

function makeBlock(id, kind, rot, row, col, status = "placed") {
  return { id, kind, rot, row, col, status, area: KIND_AREA[kind] };
}

function blockArea(kind) {
  return KIND_AREA[kind];
}

function isFit(cells, rows, cols) {
  return cells.every((cell) => cell[0] >= 0 && cell[0] < rows &&
    cell[1] >= 0 && cell[1] < cols);
}

function firstEmpty(rows, cols, occupied) {
  for (let row = 0; row < rows; row += 1) {
    for (let col = 0; col < cols; col += 1) {
      if (!occupied.has(row + "," + col)) return [row, col];
    }
  }
  return null;
}

module.exports = {
  KIND_AREA, BASE_CELLS, SORT_VALUES, STATUS_VALUES,
  levelShape, normalize, rotateOffsets, footprint, makeBlock,
  blockArea, isFit, firstEmpty,
};
