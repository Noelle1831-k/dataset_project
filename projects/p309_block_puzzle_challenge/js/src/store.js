"use strict";

const PIECES = [
  { name: "I", cells: [[0, 0], [0, 1], [0, 2], [0, 3]] },
  { name: "O", cells: [[0, 0], [0, 1], [1, 0], [1, 1]] },
  { name: "T", cells: [[0, 0], [0, 1], [0, 2], [1, 1]] },
  { name: "L", cells: [[0, 0], [1, 0], [2, 0], [2, 1]] },
  { name: "S", cells: [[0, 1], [0, 2], [1, 0], [1, 1]] },
  { name: "J", cells: [[0, 0], [0, 1], [1, 1], [2, 1]] },
  { name: "Z", cells: [[0, 0], [0, 1], [1, 1], [1, 2]] },
  { name: "P", cells: [[0, 0], [0, 1], [1, 0]] },
  { name: "D", cells: [[0, 0], [0, 1]] },
];

const MAX_HISTORY = 1024;

class State {
  constructor() {
    this.size = 0;
    this.grid = [];
    this.score = 0;
    this.steps = 0;
    this.seqPos = 0;
    this.gameId = 0;
    this.gameCounter = 0;
    this.active = false;
    this.hasGame = false;
    this.offset = 0;
    this.history = [];
    this.leaderboard = [];
  }
}

function newState() {
  return new State();
}

function makeGrid(size) {
  const grid = [];
  for (let r = 0; r < size; r += 1) {
    const row = [];
    for (let c = 0; c < size; c += 1) {
      row.push(0);
    }
    grid.push(row);
  }
  return grid;
}

function pieceName(index) {
  return PIECES[index].name;
}

function pieceCells(index) {
  return PIECES[index].cells;
}

function offerIndex(state, slot) {
  return (state.offset + state.seqPos + slot) % PIECES.length;
}

function countFilled(state) {
  let total = 0;
  for (let r = 0; r < state.size; r += 1) {
    for (let c = 0; c < state.size; c += 1) {
      if (state.grid[r][c] !== 0) {
        total += 1;
      }
    }
  }
  return total;
}

function beginGame(state, size) {
  state.size = size;
  state.grid = makeGrid(size);
  state.score = 0;
  state.steps = 0;
  state.seqPos = 0;
  state.history = [];
  state.gameCounter += 1;
  state.gameId = state.gameCounter;
  state.offset = (state.gameId * 2) % PIECES.length;
  state.active = true;
  state.hasGame = true;
  return state;
}

module.exports = {
  PIECES,
  MAX_HISTORY,
  State,
  newState,
  makeGrid,
  pieceName,
  pieceCells,
  offerIndex,
  countFilled,
  beginGame,
};
