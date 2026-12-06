const parser = require("./parser");
const store = require("./store");

const MAX_HISTORY = 512;

function pending(game) {
  return game.history.length;
}

function trim(game) {
  while (pending(game) >= MAX_HISTORY) {
    game.history.shift();
  }
}

function record(game) {
  trim(game);
  game.history.push(store.make_snapshot(game));
}

function undo(game, tokens) {
  if (tokens.length !== 1) {
    return parser.fail("ARGS");
  }
  if (!game.initialized) {
    return parser.fail("NOSTATE");
  }
  if (pending(game) === 0) {
    return parser.fail("UNDO_EMPTY");
  }
  const snap = game.history.pop();
  store.restore_snapshot(game, snap);
  return "OK UNDO " + game.score + " " + game.moves + " " + game.links;
}

module.exports = { pending, record, undo };
