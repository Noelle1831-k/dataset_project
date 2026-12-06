"use strict";

const { arity, parseIntStrict } = require("./parser");

function depth(game) {
  return game.history.length;
}

function replayOne(game) {
  if (game.history.length === 0) {
    return null;
  }
  const entry = game.history.pop();
  const player = game.find(entry.pid);
  if (player === null) {
    return entry;
  }
  player.restore(entry.before);
  return entry;
}

function cmdUndo(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!arity(tokens, 2)) {
    return ["ERR ARGS"];
  }
  const steps = parseIntStrict(tokens[1], 1, 100);
  if (steps === null) {
    return ["ERR RANGE"];
  }
  if (game.history.length === 0) {
    return ["ERR NO_HISTORY"];
  }
  let done = 0;
  while (done < steps) {
    const entry = replayOne(game);
    if (entry === null) {
      break;
    }
    done += 1;
    game.undos += 1;
  }
  return ["OK UNDO " + String(done)];
}

function stackSummary(game) {
  const kinds = { set: 0, move: 0 };
  for (const entry of game.history) {
    if (kinds[entry.kind] !== undefined) {
      kinds[entry.kind] += 1;
    }
  }
  return kinds;
}

module.exports = { depth, replayOne, cmdUndo, stackSummary };
