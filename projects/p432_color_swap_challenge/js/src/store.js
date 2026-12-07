"use strict";

const STATUS_READY = 0;
const STATUS_WON = 1;
const STATUS_OVER = 2;

class GameState {
  constructor() {
    this.active = false;
    this.w = 0;
    this.h = 0;
    this.colors = 0;
    this.seed = 0;
    this.movesLeft = 0;
    this.target = 0;
    this.score = 0;
    this.cleared = 0;
    this.combo = 0;
    this.maxCombo = 0;
    this.status = STATUS_READY;
    this.board = [];
    this.history = [];
  }

  reset(w, h, colors, seed, moves, target) {
    this.active = true;
    this.w = w;
    this.h = h;
    this.colors = colors;
    this.seed = seed;
    this.movesLeft = moves;
    this.target = target;
    this.score = 0;
    this.cleared = 0;
    this.combo = 0;
    this.maxCombo = 0;
    this.status = STATUS_READY;
    this.board = new Array(w * h).fill(0);
    this.history = [];
    this.fillInitial();
  }

  index(r, c) {
    return r * this.w + c;
  }

  inBounds(r, c) {
    return r >= 0 && r < this.h && c >= 0 && c < this.w;
  }

  get(r, c) {
    return this.board[this.index(r, c)];
  }

  put(r, c, value) {
    this.board[this.index(r, c)] = value;
  }

  nextColor() {
    this.seed = (this.seed * 73 + 41) % 1000003;
    return this.seed % this.colors;
  }

  fillInitial() {
    for (let r = 0; r < this.h; r += 1) {
      for (let c = 0; c < this.w; c += 1) {
        let value = this.nextColor();
        let guard = 0;
        while (guard < this.colors) {
          const leftBad = c >= 2 && this.get(r, c - 1) === value &&
            this.get(r, c - 2) === value;
          const upBad = r >= 2 && this.get(r - 1, c) === value &&
            this.get(r - 2, c) === value;
          if (!leftBad && !upBad) {
            break;
          }
          value = (value + 1) % this.colors;
          guard += 1;
        }
        this.put(r, c, value);
      }
    }
  }

  snapshot() {
    return {
      board: this.board.slice(),
      seed: this.seed,
      moves: this.movesLeft,
      score: this.score,
      cleared: this.cleared,
      combo: this.combo,
      maxCombo: this.maxCombo,
      status: this.status,
    };
  }

  restore(snap) {
    this.board = snap.board.slice();
    this.seed = snap.seed;
    this.movesLeft = snap.moves;
    this.score = snap.score;
    this.cleared = snap.cleared;
    this.combo = snap.combo;
    this.maxCombo = snap.maxCombo;
    this.status = snap.status;
  }

  colorCounts() {
    const counts = new Array(this.colors).fill(0);
    for (let i = 0; i < this.board.length; i += 1) {
      const value = this.board[i];
      if (value >= 0 && value < this.colors) {
        counts[value] += 1;
      }
    }
    return counts;
  }
}

module.exports = { GameState, STATUS_READY, STATUS_WON, STATUS_OVER };
