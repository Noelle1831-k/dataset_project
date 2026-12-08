"use strict";

const STATUS_ACTIVE = "ACTIVE";
const STATUS_WON = "WON";
const STATUS_LOST = "LOST";
const MIN_RUN = 3;

function createStream(seed) {
  return {
    state: seed,
    nextValue() {
      this.state = (this.state * 75 + 74) % 65537;
      return this.state;
    },
  };
}

class Board {
  constructor(size, colors, seed) {
    this.size = size;
    this.colors = colors;
    this.rng = createStream(seed);
    this.grid = new Array(size * size).fill(0);
    for (let index = 0; index < size * size; index += 1) {
      this.grid[index] = this.rng.nextValue() % colors;
    }
    this.stabilize();
  }

  static fromState(size, colors, rngState, grid) {
    const board = Object.create(Board.prototype);
    board.size = size;
    board.colors = colors;
    board.rng = createStream(rngState);
    board.grid = grid.slice();
    return board;
  }

  index(row, col) {
    return row * this.size + col;
  }

  colorAt(row, col) {
    return this.grid[this.index(row, col)];
  }

  swap(r1, c1, r2, c2) {
    const first = this.index(r1, c1);
    const second = this.index(r2, c2);
    const held = this.grid[first];
    this.grid[first] = this.grid[second];
    this.grid[second] = held;
  }

  findMatches() {
    const marked = new Set();
    const size = this.size;
    for (let row = 0; row < size; row += 1) {
      let start = 0;
      while (start < size) {
        let end = start;
        const value = this.grid[row * size + start];
        while (end + 1 < size && this.grid[row * size + end + 1] === value) {
          end += 1;
        }
        if (end - start + 1 >= MIN_RUN) {
          for (let col = start; col <= end; col += 1) {
            marked.add(row * size + col);
          }
        }
        start = end + 1;
      }
    }
    for (let col = 0; col < size; col += 1) {
      let start = 0;
      while (start < size) {
        let end = start;
        const value = this.grid[start * size + col];
        while (end + 1 < size && this.grid[(end + 1) * size + col] === value) {
          end += 1;
        }
        if (end - start + 1 >= MIN_RUN) {
          for (let row = start; row <= end; row += 1) {
            marked.add(row * size + col);
          }
        }
        start = end + 1;
      }
    }
    return marked;
  }

  collapseAndRefill(marked) {
    const size = this.size;
    for (let col = 0; col < size; col += 1) {
      let writeRow = size - 1;
      for (let row = size - 1; row >= 0; row -= 1) {
        const pos = row * size + col;
        if (!marked.has(pos)) {
          this.grid[writeRow * size + col] = this.grid[pos];
          writeRow -= 1;
        }
      }
      for (let row = writeRow; row >= 0; row -= 1) {
        this.grid[row * size + col] = this.rng.nextValue() % this.colors;
      }
    }
  }

  resolve(scoring) {
    let cleared = 0;
    let gain = 0;
    let combo = 0;
    for (let cycle = 0; cycle < 64; cycle += 1) {
      const marked = this.findMatches();
      if (marked.size === 0) {
        break;
      }
      combo += 1;
      cleared += marked.size;
      if (scoring) {
        gain += marked.size * 10 * combo;
      }
      this.collapseAndRefill(marked);
    }
    return { cleared, gain, combo };
  }

  stabilize() {
    this.resolve(false);
  }

  clone() {
    return Board.fromState(this.size, this.colors, this.rng.state, this.grid);
  }
}

module.exports = {
  Board,
  createStream,
  STATUS_ACTIVE,
  STATUS_WON,
  STATUS_LOST,
  MIN_RUN,
};
