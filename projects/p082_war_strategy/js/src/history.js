const { HISTORY_LIMIT, snapshot, restore } = require("./store");

function depth(game) {
  return game.history.length;
}

function record(game, name) {
  if (depth(game) >= HISTORY_LIMIT) {
    game.history.shift();
  }
  const entry = { saved: snapshot(game), name };
  game.history.push(entry);
}

function undo(game) {
  if (depth(game) === 0) {
    return null;
  }
  const entry = game.history.pop();
  restore(game, entry.saved);
  return entry.name;
}

function clear(game) {
  while (depth(game) > 0) {
    game.history.pop();
  }
}

module.exports = { depth, record, undo, clear };
