"use strict";

const { ParseError } = require("./lexer");
const { createState, cloneState, findMatches, nextRand } = require("./domain");

function initialState(width, height, colors, seed) {
  const state = createState(width, height, colors, seed);
  let rng = seed;
  for (let y = 0; y < height; y += 1) {
    const row = [];
    for (let x = 0; x < width; x += 1) {
      rng = nextRand(rng);
      row.push((rng >> 8) % colors + 1);
    }
    state.board.push(row);
  }
  state.rng = rng;
  return state;
}

function validateSwap(state, x1, y1, x2, y2) {
  for (const [x, y] of [[x1, y1], [x2, y2]]) {
    if (x < 0 || x >= state.width || y < 0 || y >= state.height) {
      throw new ParseError("ERR BOUNDS");
    }
  }
  if (x1 === x2 && y1 === y2) throw new ParseError("ERR SAME_CELL");
  if (Math.abs(x1 - x2) + Math.abs(y1 - y2) !== 1) {
    throw new ParseError("ERR NOT_ADJACENT");
  }
}

function refill(state) {
  for (let x = 0; x < state.width; x += 1) {
    let write = state.height - 1;
    for (let y = state.height - 1; y >= 0; y -= 1) {
      const value = state.board[y][x];
      if (value !== 0) {
        state.board[write][x] = value;
        write -= 1;
      }
    }
    while (write >= 0) {
      state.rng = nextRand(state.rng);
      state.board[write][x] = (state.rng >> 8) % state.colors + 1;
      write -= 1;
    }
  }
}

function resolve(state) {
  let cascades = 0;
  let removedTotal = 0;
  let gain = 0;
  while (cascades < 64) {
    const marked = findMatches(state.board, state.width, state.height);
    if (marked.size === 0) break;
    cascades += 1;
    const colors = {};
    for (const key of marked) {
      const parts = key.split(",");
      const x = parseInt(parts[0], 10);
      const y = parseInt(parts[1], 10);
      const color = state.board[y][x];
      colors[color] = (colors[color] || 0) + 1;
      state.board[y][x] = 0;
    }
    const count = marked.size;
    removedTotal += count;
    gain += count * 10 + (cascades - 1) * 5;
    for (const [key, amount] of Object.entries(colors)) {
      const color = parseInt(key, 10);
      state.cleared[color] = (state.cleared[color] || 0) + amount;
    }
    refill(state);
    state.totalCleared += count;
    state.maxCascade = Math.max(state.maxCascade, cascades);
  }
  return { removed: removedTotal, cascades, gain };
}

function attemptSwap(state, coords, journal) {
  const [x1, y1, x2, y2] = coords;
  validateSwap(state, x1, y1, x2, y2);
  const before = cloneState(state);
  const hold = state.board[y1][x1];
  state.board[y1][x1] = state.board[y2][x2];
  state.board[y2][x2] = hold;
  if (findMatches(state.board, state.width, state.height).size === 0) {
    state.board = before.board;
    return { ok: false, code: "ERR NO_MATCH" };
  }
  journal.push(before);
  const result = resolve(state);
  state.moves += 1;
  state.score += result.gain;
  state.gains.push(result.gain);
  return {
    ok: true, cleared: result.removed, cascades: result.cascades,
    gain: result.gain, score: state.score,
  };
}

function undo(state, journal) {
  return journal.pop();
}

module.exports = { initialState, resolve, attemptSwap, undo };
