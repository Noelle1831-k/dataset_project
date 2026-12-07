"use strict";

const SIZE = 9;
const CELLS = 81;
const MAX_HISTORY = 20000;

function newBoard() {
  return {
    cells: new Array(CELLS).fill(0),
    givens: new Array(CELLS).fill(false),
    ready: false,
    givensCount: 0,
    moves: 0,
    invalid: 0,
    hints: 0,
    undos: 0,
    history: [],
  };
}

function indexOf(row, col) {
  return (row - 1) * SIZE + (col - 1);
}

function resetBoard(board) {
  board.cells = new Array(CELLS).fill(0);
  board.givens = new Array(CELLS).fill(false);
  board.ready = false;
  board.givensCount = 0;
  board.moves = 0;
  board.invalid = 0;
  board.hints = 0;
  board.undos = 0;
  board.history = [];
}

function countConflicts(cells) {
  let total = 0;
  for (let start = 0; start < CELLS; start += SIZE) {
    for (let left = 0; left < SIZE; left += 1) {
      const value = cells[start + left];
      if (value === 0) {
        continue;
      }
      for (let right = left + 1; right < SIZE; right += 1) {
        if (cells[start + right] === value) {
          total += 1;
        }
      }
    }
  }
  for (let col = 0; col < SIZE; col += 1) {
    for (let top = 0; top < SIZE; top += 1) {
      const value = cells[top * SIZE + col];
      if (value === 0) {
        continue;
      }
      for (let bottom = top + 1; bottom < SIZE; bottom += 1) {
        if (cells[bottom * SIZE + col] === value) {
          total += 1;
        }
      }
    }
  }
  for (let boxRow = 0; boxRow < SIZE; boxRow += 3) {
    for (let boxCol = 0; boxCol < SIZE; boxCol += 3) {
      for (let a = 0; a < 9; a += 1) {
        const rowA = boxRow + Math.floor(a / 3);
        const colA = boxCol + (a % 3);
        const value = cells[rowA * SIZE + colA];
        if (value === 0) {
          continue;
        }
        for (let b = a + 1; b < 9; b += 1) {
          const rowB = boxRow + Math.floor(b / 3);
          const colB = boxCol + (b % 3);
          if (cells[rowB * SIZE + colB] === value) {
            total += 1;
          }
        }
      }
    }
  }
  return total;
}

function loadPuzzle(board, text) {
  if (text.length !== CELLS) {
    return "BAD_PUZZLE";
  }
  const parsed = [];
  const given = [];
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch === "." || ch === "0") {
      parsed.push(0);
      given.push(false);
    } else if (ch >= "1" && ch <= "9") {
      parsed.push(ch.charCodeAt(0) - 48);
      given.push(true);
    } else {
      return "BAD_PUZZLE";
    }
  }
  if (countConflicts(parsed) > 0) {
    return "INIT_CONFLICT";
  }
  resetBoard(board);
  board.cells = parsed;
  board.givens = given;
  board.givensCount = given.reduce((sum, flag) => sum + (flag ? 1 : 0), 0);
  board.ready = true;
  return "OK";
}

function filledCount(board) {
  let total = 0;
  for (const value of board.cells) {
    if (value !== 0) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  SIZE,
  CELLS,
  MAX_HISTORY,
  newBoard,
  indexOf,
  resetBoard,
  countConflicts,
  loadPuzzle,
  filledCount,
};
