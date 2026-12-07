"use strict";

function createRegistry() {
  const state = {
    config: null,
    rolls: {},
    ordered: [],
    players: {},
    nextPlayer: 1,
    totalSum: 0,
  };

  function reset(config) {
    state.config = config;
    state.rolls = {};
    state.ordered = [];
    state.players = {};
    state.nextPlayer = 1;
    state.totalSum = 0;
  }

  function playerId(name) {
    if (!Object.prototype.hasOwnProperty.call(state.players, name)) {
      state.players[name] = state.nextPlayer;
      state.nextPlayer += 1;
    }
    return state.players[name];
  }

  function add(roll) {
    state.rolls[roll.rollId] = roll;
    state.ordered.push(roll.rollId);
    state.totalSum += roll.total;
  }

  function get(rollId) {
    return state.rolls[rollId];
  }

  function allRolls() {
    return state.ordered.map((rollId) => state.rolls[rollId]);
  }

  function restore(ordered, players, nextPlayer, sequence, nextRoll) {
    state.ordered = ordered.slice();
    const kept = {};
    for (const rollId of state.ordered) {
      kept[rollId] = state.rolls[rollId];
    }
    state.rolls = kept;
    state.players = { ...players };
    state.nextPlayer = nextPlayer;
    state.totalSum = state.ordered.reduce(
      (sum, rollId) => sum + state.rolls[rollId].total, 0,
    );
    return { sequence, nextRoll };
  }

  return {
    state, reset, playerId, add, get, allRolls, restore,
    activeCount: () => state.ordered.length,
    initialized: () => state.config !== null,
  };
}

module.exports = { createRegistry };
