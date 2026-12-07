"use strict";

// Bounded snapshot undo stack; frames capture the empire before a mutation.

const store = require("./store");

const MAX_UNDO = 512;

function push(game) {
  if (game.past.length >= MAX_UNDO) {
    game.past.shift();
  }
  game.past.push(store.snapshot(game));
}

function depth(game) {
  return game.past.length;
}

function cmdUndo(game) {
  if (!game.ready) {
    return "ERR STATE";
  }
  if (game.past.length === 0) {
    return "ERR HISTORY";
  }
  const snap = game.past.pop();
  store.restore(game, snap);
  return (
    "OK UNDO tick=" + game.tick + " credits=" + game.credits +
    " ships=" + Object.keys(game.ships).length +
    " colonies=" + Object.keys(game.colonies).length
  );
}

module.exports = { MAX_UNDO, push, depth, cmdUndo };
