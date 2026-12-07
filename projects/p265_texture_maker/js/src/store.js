"use strict";

const HASH_MOD = 1000003;
const HASH_SUB = 1000033;
const UNDO_CAP = 64;

function mixHash(seed, x, y, cell) {
  let h = (seed * 131 + x * 4099 + y * 65537 + cell * 7) % HASH_MOD;
  h = (h * 31 + 17) % HASH_MOD;
  h = (h * h + 13) % HASH_SUB;
  return h;
}

function clamp(value, low = 0, high = 255) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

class Canvas {
  constructor(width, height, base) {
    this.width = width;
    this.height = height;
    this.grid = [];
    const seed = clamp(base);
    for (let i = 0; i < width * height; i += 1) {
      this.grid.push(seed);
    }
  }

  index(x, y) {
    return y * this.width + x;
  }

  get(x, y) {
    return this.grid[this.index(x, y)];
  }

  put(x, y, value) {
    this.grid[this.index(x, y)] = value;
  }

  copyGrid() {
    return this.grid.slice();
  }

  load(grid, width, height) {
    this.grid = grid.slice();
    this.width = width;
    this.height = height;
  }

  pixelCount() {
    return this.width * this.height;
  }
}

module.exports = { HASH_MOD, HASH_SUB, UNDO_CAP, mixHash, clamp, Canvas };
