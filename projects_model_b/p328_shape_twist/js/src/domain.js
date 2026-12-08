/* Puzzle constants, binary silhouette validation and tile transformations. */
const SHAPE_KINDS = ["S", "T", "C"];
const SHAPE_BOX = { S: 2, T: 2, C: 3 };
const BASE_CELLS = {
  S: [[0, 0], [1, 0], [0, 1], [1, 1]],
  T: [[0, 0], [1, 0], [0, 1]],
  C: [[0, 1], [1, 0], [1, 1], [1, 2], [2, 1]],
};

function parseMask(text, rows, cols) {
  const pieces = text.split("/");
  if (pieces.length !== rows) {
    return null;
  }
  const grid = [];
  let total = 0;
  for (const row of pieces) {
    if (row.length !== cols) {
      return null;
    }
    const line = [];
    for (const char of row) {
      if (char !== "0" && char !== "1") {
        return null;
      }
      line.push(char === "1" ? 1 : 0);
      total += line[line.length - 1];
    }
    grid.push(line);
  }
  return total === 0 ? null : grid;
}

function targetCount(mask) {
  let total = 0;
  for (const row of mask) {
    for (const value of row) {
      total += value;
    }
  }
  return total;
}

function shapeCells(kind, rot, flip, x, y) {
  const box = SHAPE_BOX[kind];
  const result = [];
  for (const [bx, by] of BASE_CELLS[kind]) {
    let cx = flip ? box - 1 - bx : bx;
    let cy = by;
    let turn = 0;
    while (turn < rot) {
      const nx = box - 1 - cy;
      const ny = cx;
      cx = nx;
      cy = ny;
      turn += 1;
    }
    result.push([x + cx, y + cy]);
  }
  return result;
}

function cellsInBounds(cells, rows, cols) {
  for (const [x, y] of cells) {
    if (x < 0 || y < 0 || x >= cols || y >= rows) {
      return false;
    }
  }
  return true;
}

module.exports = { SHAPE_KINDS, parseMask, targetCount, shapeCells, cellsInBounds };
