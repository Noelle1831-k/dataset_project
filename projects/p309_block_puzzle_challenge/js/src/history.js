"use strict";

const { MAX_HISTORY, makeGrid } = require("./store");

function takeSnapshot(state) {
  const cells = [];
  for (let r = 0; r < state.size; r += 1) {
    for (let c = 0; c < state.size; c += 1) {
      cells.push(state.grid[r][c]);
    }
  }
  const entry = {
    size: state.size,
    cells,
    score: state.score,
    steps: state.steps,
    seqPos: state.seqPos,
    active: state.active,
    lbLen: state.leaderboard.length,
  };
  state.history.push(entry);
  while (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
  return entry;
}

function restore(state, entry) {
  const size = entry.size;
  const grid = makeGrid(size);
  let index = 0;
  for (let r = 0; r < size; r += 1) {
    for (let c = 0; c < size; c += 1) {
      grid[r][c] = entry.cells[index];
      index += 1;
    }
  }
  state.grid = grid;
  state.score = entry.score;
  state.steps = entry.steps;
  state.seqPos = entry.seqPos;
  state.active = entry.active;
  while (state.leaderboard.length > entry.lbLen) {
    state.leaderboard.pop();
  }
}

function cmdUndo(state, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  if (state.history.length === 0) {
    return ["ERR NO_HISTORY"];
  }
  const entry = state.history.pop();
  restore(state, entry);
  return ["UNDO score=" + state.score + " steps=" + state.steps];
}

module.exports = { takeSnapshot, restore, cmdUndo };
