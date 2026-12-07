"use strict";

const { snapshot, restore } = require("./store");

const UNDO_LIMIT = 64;

function record(game, saved = null) {
  const copy = saved === null ? snapshot(game) : saved;
  game.history.push(copy);
  if (game.history.length > UNDO_LIMIT) {
    game.history.shift();
  }
  return game.history.length;
}

function undo(game) {
  if (game.history.length === 0) {
    return null;
  }
  const saved = game.history.pop();
  restore(game, saved);
  return saved;
}

function canUndo(game) {
  return game.history.length > 0;
}

module.exports = { UNDO_LIMIT, record, undo, canUndo };
