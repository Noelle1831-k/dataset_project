"use strict";

const { clonePieceMap } = require("./store");

class Snapshot {
  constructor(action, pieces) {
    this.action = action;
    this.pieces = pieces;
  }
}

function recordSnapshot(game, action) {
  game.undoStack.push(new Snapshot(action, clonePieceMap(game.pieces)));
}

function historySize(game) {
  return game.undoStack.length;
}

function lastAction(game) {
  if (game.undoStack.length === 0) {
    return "NONE";
  }
  return game.undoStack[game.undoStack.length - 1].action;
}

function undoCount(game, count) {
  if (count < 1 || count > game.undoStack.length) {
    return "ERR UNDO_EMPTY";
  }
  for (let step = 0; step < count; step += 1) {
    const snap = game.undoStack.pop();
    game.pieces = clonePieceMap(snap.pieces);
  }
  return "OK UNDO";
}

function clearHistory(game) {
  game.undoStack = [];
}

module.exports = {
  recordSnapshot,
  historySize,
  lastAction,
  undoCount,
  clearHistory,
};
