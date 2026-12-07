"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function initGame(state, game, names) {
  if (!parser.validName(game, 20)) {
    return "ARG";
  }
  if (names.length < 2) {
    return "ARG";
  }
  if (names.length > 8) {
    return "TOO_MANY_PLAYERS";
  }
  const seen = new Set();
  for (let index = 0; index < names.length; index += 1) {
    const name = names[index];
    if (!parser.validName(name, 16)) {
      return "ARG";
    }
    if (seen.has(name)) {
      return "DUPLICATE_PLAYER";
    }
    seen.add(name);
  }
  store.resetState(state, game, names);
  return null;
}

function scorePlayer(state, name, raw) {
  if (!state.initialized) {
    return "NOT_INITIALIZED";
  }
  const index = store.findPlayer(state, name);
  if (index < 0) {
    return "UNKNOWN_PLAYER";
  }
  const player = state.players[index];
  let applied = raw;
  if (state.ruleEnabled && raw >= state.threshold) {
    applied = raw + state.bonus;
  }
  const action = history.scoreAction(index, player, state.turn);
  history.pushAction(state, action);
  player.total += applied;
  player.plays += 1;
  player.last = applied;
  if (applied > player.best) {
    player.best = applied;
  }
  state.turn += 1;
  return null;
}

function setRule(state, threshold, bonus) {
  if (!state.initialized) {
    return "NOT_INITIALIZED";
  }
  history.pushAction(state, history.ruleAction(state));
  state.ruleEnabled = true;
  state.threshold = threshold;
  state.bonus = bonus;
  return null;
}

function clearRule(state) {
  if (!state.initialized) {
    return "NOT_INITIALIZED";
  }
  history.pushAction(state, history.ruleAction(state));
  state.ruleEnabled = false;
  state.threshold = 0;
  state.bonus = 0;
  return null;
}

module.exports = { initGame, scorePlayer, setRule, clearRule };
