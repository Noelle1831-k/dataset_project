"use strict";

const MAX_CELL = 9;
const MAX_BOARD = 100;

function newState() {
  return {
    n: 0,
    cells: [],
    players: new Map(),
    history: [],
    tick: 0,
    consumed: 0,
    ready: false,
  };
}

function resetState(state, n) {
  state.n = n;
  state.cells = new Array(n).fill(0);
  state.players = new Map();
  state.history = [];
  state.tick = 0;
  state.consumed = 0;
  state.ready = true;
}

function isReady(state) {
  return state.ready && state.n > 0;
}

function inBounds(state, pos) {
  return pos >= 0 && pos < state.n;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function playerCount(state) {
  return state.players.size;
}

function getPlayer(state, pid) {
  if (state.players.has(pid)) {
    return state.players.get(pid);
  }
  return null;
}

function addPlayer(state, pid, pos, res) {
  const player = { id: pid, pos: pos, res: res, score: 0 };
  state.players.set(pid, player);
  return player;
}

function removePlayer(state, pid) {
  return state.players.delete(pid);
}

function sortedIds(state) {
  return Array.from(state.players.keys()).sort(compareIds);
}

function cellValue(state, pos) {
  if (!inBounds(state, pos)) {
    return 0;
  }
  return state.cells[pos];
}

function setCell(state, pos, value) {
  if (!inBounds(state, pos)) {
    return false;
  }
  let capped = value;
  if (capped < 0) {
    capped = 0;
  }
  if (capped > MAX_CELL) {
    capped = MAX_CELL;
  }
  state.cells[pos] = capped;
  return true;
}

function collectCell(state, pos) {
  if (!inBounds(state, pos)) {
    return 0;
  }
  const value = state.cells[pos];
  state.cells[pos] = 0;
  if (value > 0) {
    state.consumed += 1;
  }
  return value;
}

function boardCapacityOk(n) {
  return n >= 1 && n <= MAX_BOARD;
}

module.exports = {
  MAX_CELL,
  MAX_BOARD,
  newState,
  resetState,
  isReady,
  inBounds,
  compareIds,
  playerCount,
  getPlayer,
  addPlayer,
  removePlayer,
  sortedIds,
  cellValue,
  setCell,
  collectCell,
  boardCapacityOk,
};
