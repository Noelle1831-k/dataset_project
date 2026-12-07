"use strict";

const { MAX_HISTORY } = require("./store");

function available(game) {
  return game.history.length;
}

function trim(game) {
  let overflow = game.history.length - MAX_HISTORY;
  while (overflow > 0) {
    game.history.shift();
    overflow -= 1;
  }
  return game.history.length;
}

function record(game) {
  const snapshot = game.snapshot();
  game.history.push(snapshot);
  trim(game);
  return game.history.length;
}

function canUndo(game, steps) {
  if (steps < 1 || steps > MAX_HISTORY) {
    return false;
  }
  return available(game) >= steps;
}

function undo(game, steps) {
  if (!canUndo(game, steps)) {
    return false;
  }
  let snapshot = null;
  for (let i = 0; i < steps; i += 1) {
    snapshot = game.history.pop();
  }
  game.restore(snapshot);
  return true;
}

module.exports = { available, trim, record, canUndo, undo };
