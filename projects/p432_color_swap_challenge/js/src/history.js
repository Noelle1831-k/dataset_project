"use strict";

const MAX_HISTORY = 1000;

function pushSnapshot(game, snap) {
  if (game.history.length >= MAX_HISTORY) {
    game.history.shift();
  }
  game.history.push(snap);
}

function record(game) {
  const snap = game.snapshot();
  pushSnapshot(game, snap);
  return snap;
}

function historyDepth(game) {
  return game.history.length;
}

function lastSnapshot(game) {
  if (game.history.length === 0) {
    return null;
  }
  return game.history[game.history.length - 1];
}

function hasUndo(game) {
  return game.active && game.history.length > 0;
}

function undo(game) {
  if (!game.active) {
    return "NOT_INITIALIZED";
  }
  if (game.history.length === 0) {
    return "NO_UNDO";
  }
  const snap = game.history.pop();
  game.restore(snap);
  return null;
}

module.exports = {
  pushSnapshot, record, historyDepth, lastSnapshot, hasUndo, undo, MAX_HISTORY,
};
