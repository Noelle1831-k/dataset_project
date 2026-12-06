"use strict";

const store = require("./store");

function historyDepth(state) {
  return state.history.length;
}

function lastKind(state) {
  if (state.history.length === 0) {
    return "";
  }
  return state.history[state.history.length - 1].kind;
}

function restoreCell(state, entry) {
  store.setCell(state, entry.cell, entry.value);
  if (entry.value > 0 && state.consumed > 0) {
    state.consumed -= 1;
  }
}

function undoAdd(state, entry) {
  if (store.removePlayer(state, entry.id)) {
    return ["OK UNDO ADD " + entry.id];
  }
  return ["ERR NOTFOUND"];
}

function undoSeed(state, entry) {
  store.setCell(state, entry.cell, entry.value);
  return ["OK UNDO SEED " + entry.cell];
}

function undoMove(state, entry) {
  const player = store.getPlayer(state, entry.id);
  if (player === null) {
    return ["ERR NOTFOUND"];
  }
  player.pos = entry.pos;
  player.res = entry.res;
  player.score = entry.score;
  restoreCell(state, entry);
  return ["OK UNDO MOVE " + entry.id];
}

function undoAct(state, entry) {
  const player = store.getPlayer(state, entry.id);
  if (player === null) {
    return ["ERR NOTFOUND"];
  }
  player.score = entry.score;
  player.res = player.res + 1;
  restoreCell(state, entry);
  return ["OK UNDO ACT " + entry.id];
}

function cmdUndo(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  if (state.history.length === 0) {
    return ["ERR NOHIST"];
  }
  const entry = state.history.pop();
  const kind = entry.kind;
  state.tick += 1;
  if (kind === "ADD") {
    return undoAdd(state, entry);
  }
  if (kind === "SEED") {
    return undoSeed(state, entry);
  }
  if (kind === "MOVE") {
    return undoMove(state, entry);
  }
  if (kind === "ACT") {
    return undoAct(state, entry);
  }
  return ["ERR SYNTAX"];
}

module.exports = { historyDepth, lastKind, cmdUndo };
