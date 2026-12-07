"use strict";

const { STAR, parseIntToken } = require("./parser");
const { UNREACHABLE } = require("./store");

function cmdState(game, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  return (
    "STATE " +
    game.level +
    " " +
    game.pr +
    " " +
    game.pc +
    " " +
    game.score +
    " " +
    game.ticks +
    " " +
    game.moves +
    " " +
    game.stars +
    " " +
    (game.completed ? 1 : 0)
  );
}

function pathDistance(game, targetR, targetC) {
  const field = game.distances();
  if (!game.inBounds(targetR, targetC)) {
    return UNREACHABLE;
  }
  return field[game.index(targetR, targetC)];
}

function cmdPath(game, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const r = parseIntToken(args[0]);
  const c = parseIntToken(args[1]);
  if (r === null || c === null) {
    return "ERR ARGS";
  }
  if (r < 0 || c < 0 || r >= game.rows || c >= game.cols) {
    return "ERR RANGE";
  }
  const dist = pathDistance(game, r, c);
  if (dist === UNREACHABLE) {
    return "NOPATH";
  }
  return "PATH " + dist;
}

function reachableStars(game) {
  const field = game.distances();
  const found = [];
  for (let r = 0; r < game.rows; r += 1) {
    for (let c = 0; c < game.cols; c += 1) {
      if (game.cell(r, c) !== STAR) {
        continue;
      }
      const dist = field[game.index(r, c)];
      if (dist === UNREACHABLE) {
        continue;
      }
      found.push([dist, r, c]);
    }
  }
  return found;
}

module.exports = { cmdState, cmdPath, pathDistance, reachableStars };
