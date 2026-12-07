"use strict";

// Undo stack: record action inverses and replay them in LIFO order.

function pushSpawn(game, id) {
  game.history.push({ kind: "SPAWN", id: id });
}

function pushShot(game, target) {
  game.history.push({
    kind: "SHOT",
    id: target.id,
    hp: target.hp,
    shots: target.shots,
    hits: target.hits,
    score: target.score,
    gscore: game.score,
    gshots: game.shots,
    ghits: game.hits,
  });
}

function depth(game) {
  return game.history.length;
}

function applyShotUndo(game, record) {
  const target = game.find(record.id);
  if (target === null) {
    return false;
  }
  target.hp = record.hp;
  target.shots = record.shots;
  target.hits = record.hits;
  target.score = record.score;
  game.score = record.gscore;
  game.shots = record.gshots;
  game.hits = record.ghits;
  return true;
}

function cmdUndo(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (toks.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  if (game.history.length === 0) {
    return ["ERR EMPTY_STACK"];
  }
  const record = game.history.pop();
  if (record.kind === "SPAWN") {
    game.remove(record.id);
    return ["OK UNDO SPAWN " + record.id];
  }
  if (!applyShotUndo(game, record)) {
    return ["ERR NO_TARGET"];
  }
  return ["OK UNDO SHOT " + record.id];
}

module.exports = { pushSpawn, pushShot, depth, applyShotUndo, cmdUndo };
