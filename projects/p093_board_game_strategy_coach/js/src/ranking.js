"use strict";

const { ACTIONS, scoreOf } = require("./store");
const { numericKey } = require("./query");

const ACTION_ORDER = ACTIONS.slice().sort();

function rankKey(player) {
  return [-scoreOf(player), -player.vp, numericKey(player)];
}

function rankedPlayers(game) {
  return game.players.slice().sort((a, b) => {
    const left = rankKey(a);
    const right = rankKey(b);
    for (let index = 0; index < 3; index += 1) {
      if (left[index] !== right[index]) {
        return left[index] - right[index];
      }
    }
    return 0;
  });
}

function topK(game, k) {
  if (k <= 0) {
    return [];
  }
  return rankedPlayers(game).slice(0, k);
}

function worstPlayer(game) {
  if (game.players.length === 0) {
    return null;
  }
  const ordered = rankedPlayers(game);
  return ordered[ordered.length - 1];
}

function cmdState(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  const ordered = rankedPlayers(game);
  const lines = ["STATE " + String(ordered.length)];
  for (let index = 0; index < ordered.length; index += 1) {
    const player = ordered[index];
    lines.push(
      "RANK " + String(index + 1) + " " + player.pid + " " + String(scoreOf(player))
    );
  }
  return lines;
}

function spread(game) {
  if (game.players.length === 0) {
    return 0;
  }
  const ordered = rankedPlayers(game);
  return scoreOf(ordered[0]) - scoreOf(ordered[ordered.length - 1]);
}

module.exports = {
  ACTION_ORDER,
  rankKey,
  rankedPlayers,
  topK,
  worstPlayer,
  cmdState,
  spread,
};
