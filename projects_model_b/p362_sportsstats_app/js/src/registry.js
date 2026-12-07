"use strict";

const domain = require("./domain");

function createRegistry() {
  const players = new Map();

  function add(player) {
    players.set(player.playerId, player);
  }

  function has(playerId) {
    return players.has(playerId);
  }

  function get(playerId) {
    return players.get(playerId);
  }

  function remove(playerId) {
    const existing = players.get(playerId);
    players.delete(playerId);
    return existing;
  }

  function count() {
    return players.size;
  }

  function listPlayers() {
    const ids = Array.from(players.keys()).sort();
    return ids.map((playerId) => players.get(playerId));
  }

  function total(metricName) {
    let sum = 0;
    for (const player of players.values()) {
      sum += domain.playerMetric(player, metricName);
    }
    return sum;
  }

  function snapshot() {
    const state = new Map();
    for (const [playerId, player] of players.entries()) {
      state.set(playerId, domain.clonePlayer(player));
    }
    return state;
  }

  function restore(state) {
    players.clear();
    for (const [playerId, player] of state.entries()) {
      players.set(playerId, domain.clonePlayer(player));
    }
  }

  function containsName(name) {
    for (const player of players.values()) {
      if (player.name === name) {
        return true;
      }
    }
    return false;
  }

  return {
    add,
    has,
    get,
    remove,
    count,
    listPlayers,
    total,
    snapshot,
    restore,
    containsName,
  };
}

module.exports = { createRegistry };
