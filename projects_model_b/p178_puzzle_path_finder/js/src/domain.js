"use strict";

const DIRS = ["U", "R", "D", "L"];
const DX = [0, 1, 0, -1];
const DY = [-1, 0, 1, 0];
const MIN_SIZE = 2;
const MAX_SIZE = 16;
const MAX_ARROWS = 64;
const RUNNING = "RUNNING";
const COMPLETE = "COMPLETE";
const STUCK = "STUCK";

function createArrow(ident, x, y, dir) {
  return { ident, x, y, dir };
}

function dirIndex(raw) {
  const idx = DIRS.indexOf(raw);
  return idx < 0 ? null : idx;
}

function dirName(index) {
  return DIRS[((index % 4) + 4) % 4];
}

function rotateIndex(index, steps) {
  return (index + steps) % 4;
}

function validCell(size, x, y) {
  return x >= 0 && x < size && y >= 0 && y < size;
}

function manhattan(ax, ay, bx, by) {
  return Math.abs(ax - bx) + Math.abs(ay - by);
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  DIRS,
  DX,
  DY,
  MIN_SIZE,
  MAX_SIZE,
  MAX_ARROWS,
  RUNNING,
  COMPLETE,
  STUCK,
  createArrow,
  dirIndex,
  dirName,
  rotateIndex,
  validCell,
  manhattan,
  compareText,
};
