"use strict";

const COLOR_COUNT = 6;
const MIN_SIZE = 3;
const MAX_SIZE = 10;
const EMPTY_CELL = 0;

function createBoard(width, height, cells) {
  return {
    width,
    height,
    cells: cells.slice(),
    index(x, y) {
      return y * width + x;
    },
    get(x, y) {
      if (x < 0 || y < 0 || x >= this.width || y >= this.height) {
        return EMPTY_CELL;
      }
      return this.cells[this.index(x, y)];
    },
    put(x, y, value) {
      if (x >= 0 && y >= 0 && x < this.width && y < this.height) {
        this.cells[this.index(x, y)] = value;
      }
    },
    swap(x1, y1, x2, y2) {
      const first = this.index(x1, y1);
      const second = this.index(x2, y2);
      const held = this.cells[first];
      this.cells[first] = this.cells[second];
      this.cells[second] = held;
    },
    clone() {
      return createBoard(this.width, this.height, this.cells);
    },
  };
}

function buildBoard(width, height, cells) {
  if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
    return { board: null, error: "BAD_ARG" };
  }
  if (cells.length !== width * height) {
    return { board: null, error: "SYNTAX" };
  }
  for (const value of cells) {
    if (value < 1 || value > COLOR_COUNT) {
      return { board: null, error: "BAD_ARG" };
    }
  }
  return { board: createBoard(width, height, cells), error: null };
}

function matchMask(board) {
  const marked = new Array(board.width * board.height).fill(false);
  for (let y = 0; y < board.height; y += 1) {
    let x = 0;
    while (x < board.width) {
      const value = board.get(x, y);
      let end = x + 1;
      while (end < board.width && board.get(end, y) === value) {
        end += 1;
      }
      if (value !== EMPTY_CELL && end - x >= 3) {
        for (let pos = x; pos < end; pos += 1) {
          marked[y * board.width + pos] = true;
        }
      }
      x = end;
    }
  }
  for (let x = 0; x < board.width; x += 1) {
    let y = 0;
    while (y < board.height) {
      const value = board.get(x, y);
      let end = y + 1;
      while (end < board.height && board.get(x, end) === value) {
        end += 1;
      }
      if (value !== EMPTY_CELL && end - y >= 3) {
        for (let pos = y; pos < end; pos += 1) {
          marked[pos * board.width + x] = true;
        }
      }
      y = end;
    }
  }
  return marked;
}

function hasMatch(board) {
  return matchMask(board).some((hit) => hit);
}

function clearMatches(board) {
  const marked = matchMask(board);
  let removed = 0;
  for (let index = 0; index < marked.length; index += 1) {
    if (marked[index]) {
      board.cells[index] = EMPTY_CELL;
      removed += 1;
    }
  }
  return removed;
}

function applyGravity(board) {
  for (let x = 0; x < board.width; x += 1) {
    const kept = [];
    for (let y = 0; y < board.height; y += 1) {
      if (board.get(x, y) !== EMPTY_CELL) {
        kept.push(board.get(x, y));
      }
    }
    const missing = board.height - kept.length;
    for (let y = 0; y < board.height; y += 1) {
      board.put(x, y, y < missing ? EMPTY_CELL : kept[y - missing]);
    }
  }
}

module.exports = {
  COLOR_COUNT,
  EMPTY_CELL,
  MAX_SIZE,
  MIN_SIZE,
  applyGravity,
  buildBoard,
  clearMatches,
  createBoard,
  hasMatch,
  matchMask,
};
