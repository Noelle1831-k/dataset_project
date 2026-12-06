"use strict";

const { restore, snapshot } = require("./store");

const CAPACITY = 2048;

function push(game) {
  if (game.history.length >= CAPACITY) {
    game.history.shift();
  }
  game.history.push(snapshot(game));
}

function depth(game) {
  return game.history.length;
}

function hasSnapshot(game) {
  return game.history.length > 0;
}

function undo(game) {
  if (!hasSnapshot(game)) {
    return false;
  }
  const saved = game.history.pop();
  restore(game, saved);
  return true;
}

function clear(game) {
  if (game.history.length === 0) {
    return;
  }
  game.history.length = 0;
}

module.exports = { CAPACITY, push, depth, hasSnapshot, undo, clear };
