"use strict";

const { collectMatches } = require("./mutations");

function immediateGain(game, r1, c1, r2, c2) {
  const board = game.board;
  const first = board[r1][c1];
  board[r1][c1] = board[r2][c2];
  board[r2][c2] = first;
  const blocks = collectMatches(game).size;
  const second = board[r1][c1];
  board[r1][c1] = board[r2][c2];
  board[r2][c2] = second;
  return blocks === 0 ? 0 : blocks * 10;
}

function candidateSwaps(game) {
  const candidates = [];
  const n = game.n;
  for (let row = 0; row < n; row += 1) {
    for (let col = 0; col < n; col += 1) {
      if (col + 1 < n) {
        const gain = immediateGain(game, row, col, row, col + 1);
        if (gain > 0) {
          candidates.push([gain, row, col, row, col + 1]);
        }
      }
      if (row + 1 < n) {
        const gain = immediateGain(game, row, col, row + 1, col);
        if (gain > 0) {
          candidates.push([gain, row, col, row + 1, col]);
        }
      }
    }
  }
  return candidates;
}

function compareCandidates(a, b) {
  if (a[0] !== b[0]) {
    return b[0] - a[0];
  }
  for (let index = 1; index <= 4; index += 1) {
    if (a[index] !== b[index]) {
      return a[index] - b[index];
    }
  }
  return 0;
}

function bestMoves(game, limit) {
  const candidates = candidateSwaps(game).sort(compareCandidates);
  const selected = candidates.slice(0, limit);
  const lines = ["BEST " + selected.length];
  for (const item of selected) {
    lines.push(
      "B " + item[1] + " " + item[2] + " " + item[3] + " " + item[4] +
        " " + item[0]
    );
  }
  return lines;
}

module.exports = { immediateGain, candidateSwaps, bestMoves };
