"use strict";

const LEVEL_MIN = 1;
const LEVEL_MAX = 9;
const SIZE_MIN = 3;
const SIZE_MAX = 21;
const DEFAULT_LEVEL = 1;
const DEFAULT_SIZE = 9;

const OPEN = "open";
const WALL = "wall";
const STAR = "star";

const DIRECTIONS = { N: [-1, 0], S: [1, 0], W: [0, -1], E: [0, 1] };
const KINDS = ["star", "wall", "open"];
const SORTS = ["dist", "row", "col"];

function inBounds(rows, cols, row, col) {
  return row >= 0 && row < rows && col >= 0 && col < cols;
}

function isWallCell(level, row, col) {
  return (row * 7 + col * 13 + level * 11) % 17 === 0;
}

function isStarCell(level, row, col) {
  return (row * 5 + col * 3 + level * 7) % 23 === 0;
}

function exitCell(rows, cols) {
  return { row: rows - 1, col: cols - 1 };
}

function stepCell(row, col, direction) {
  const delta = DIRECTIONS[direction];
  if (delta === undefined) {
    return { row, col };
  }
  return { row: row + delta[0], col: col + delta[1] };
}

function manhattan(origin, target) {
  return Math.abs(origin.row - target.row) + Math.abs(origin.col - target.col);
}

function buildGrid(level, rows, cols) {
  const grid = [];
  const exit = exitCell(rows, cols);
  for (let row = 0; row < rows; row += 1) {
    const line = [];
    for (let col = 0; col < cols; col += 1) {
      if ((row === 0 && col === 0) || (row === exit.row && col === exit.col)) {
        line.push(OPEN);
      } else if (isWallCell(level, row, col)) {
        line.push(WALL);
      } else {
        line.push(isStarCell(level, row, col) ? STAR : OPEN);
      }
    }
    grid.push(line);
  }
  return grid;
}

function cellKind(grid, row, col) {
  if (grid.length === 0 || !inBounds(grid.length, grid[0].length, row, col)) {
    return null;
  }
  return grid[row][col];
}

function collectableStar(grid, row, col) {
  return cellKind(grid, row, col) === STAR;
}

module.exports = {
  LEVEL_MIN, LEVEL_MAX, SIZE_MIN, SIZE_MAX, DEFAULT_LEVEL, DEFAULT_SIZE,
  OPEN, WALL, STAR, DIRECTIONS, KINDS, SORTS,
  inBounds, isWallCell, isStarCell, exitCell, stepCell, manhattan,
  buildGrid, cellKind, collectableStar,
};
