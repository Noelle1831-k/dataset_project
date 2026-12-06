"use strict";

const MAX_SIDE = 8;
const MAX_CELLS = 36;
const LCG_MOD = 2147483647;
const LCG_MULT = 48271;

class Puzzle {
  constructor(puzzleId, category, rows, cols, seed) {
    this.id = puzzleId;
    this.category = category;
    this.rows = rows;
    this.cols = cols;
    this.n = rows * cols;
    this.slots = [];
    this.rotations = [];
    this.history = [];
    for (let index = 0; index < this.n; index += 1) {
      this.slots.push(index);
      this.rotations.push(0);
    }
    let state = (seed % LCG_MOD) + 1;
    for (let index = this.n - 1; index > 0; index -= 1) {
      state = (state * LCG_MULT) % LCG_MOD;
      const swapAt = state % (index + 1);
      const saved = this.slots[index];
      this.slots[index] = this.slots[swapAt];
      this.slots[swapAt] = saved;
    }
    for (let piece = 0; piece < this.n; piece += 1) {
      state = (state * LCG_MULT) % LCG_MOD;
      this.rotations[piece] = (state % 4) * 90;
    }
    if (this.n > 1 && this.isIdentity()) {
      const saved = this.slots[0];
      this.slots[0] = this.slots[1];
      this.slots[1] = saved;
    }
  }

  isIdentity() {
    for (let slot = 0; slot < this.n; slot += 1) {
      if (this.slots[slot] !== slot || this.rotations[this.slots[slot]] !== 0) {
        return false;
      }
    }
    return true;
  }
}

class Store {
  constructor() {
    this.puzzles = Object.create(null);
  }

  exists(puzzleId) {
    return Object.prototype.hasOwnProperty.call(this.puzzles, puzzleId);
  }

  add(puzzle) {
    if (this.exists(puzzle.id)) {
      return false;
    }
    this.puzzles[puzzle.id] = puzzle;
    return true;
  }

  get(puzzleId) {
    if (!this.exists(puzzleId)) {
      return null;
    }
    return this.puzzles[puzzleId];
  }

  all() {
    const keys = Object.keys(this.puzzles).sort();
    const result = [];
    for (let index = 0; index < keys.length; index += 1) {
      result.push(this.puzzles[keys[index]]);
    }
    return result;
  }

  categories() {
    const found = new Set();
    for (const puzzle of this.all()) {
      found.add(puzzle.category);
    }
    return Array.from(found).sort();
  }

  count() {
    return Object.keys(this.puzzles).length;
  }
}

module.exports = { MAX_SIDE, MAX_CELLS, Puzzle, Store };
