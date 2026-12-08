"use strict";

const LCG_A = 1103515245;
const LCG_C = 12345;
const LCG_MASK = 0x7fffffff;

function nextRand(rng) {
  return (Math.imul(rng, LCG_A) + LCG_C) & LCG_MASK;
}

function levelFor(score) {
  return Math.floor(score / 500) + 1;
}

function createState(width, height, colors, seed) {
  return {
    width, height, colors, seed, rng: seed,
    board: [], score: 0, moves: 0, totalCleared: 0, maxCascade: 0,
    gains: [], cleared: {},
  };
}

function cloneState(state) {
  const cleared = {};
  for (const [key, value] of Object.entries(state.cleared)) cleared[key] = value;
  return {
    width: state.width, height: state.height, colors: state.colors,
    seed: state.seed, rng: state.rng, board: state.board.map((row) => row.slice()),
    score: state.score, moves: state.moves, totalCleared: state.totalCleared,
    maxCascade: state.maxCascade, gains: state.gains.slice(), cleared,
  };
}

function findMatches(board, width, height) {
  const marked = new Set();
  for (let y = 0; y < height; y += 1) {
    let start = 0;
    while (start < width) {
      const color = board[y][start];
      let end = start + 1;
      while (end < width && board[y][end] === color) end += 1;
      if (end - start >= 3) {
        for (let x = start; x < end; x += 1) marked.add(x + "," + y);
      }
      start = end;
    }
  }
  for (let x = 0; x < width; x += 1) {
    let start = 0;
    while (start < height) {
      const color = board[start][x];
      let end = start + 1;
      while (end < height && board[end][x] === color) end += 1;
      if (end - start >= 3) {
        for (let y = start; y < end; y += 1) marked.add(x + "," + y);
      }
      start = end;
    }
  }
  return marked;
}

function validColor(value, colors) {
  return value >= 1 && value <= colors;
}

module.exports = {
  LCG_A, LCG_C, LCG_MASK, nextRand, levelFor, createState, cloneState,
  findMatches, validColor,
};
