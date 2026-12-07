"use strict";

function createRegistry() {
  let players = new Map();

  function add(player) {
    if (players.has(player.name)) {
      return false;
    }
    players.set(player.name, player);
    return true;
  }

  function get(name) {
    const player = players.get(name);
    return player === undefined ? null : player;
  }

  function remove(name) {
    return players.delete(name);
  }

  function count() {
    return players.size;
  }

  function allPlayers() {
    return Array.from(players.values());
  }

  function copyState() {
    const clone = new Map();
    for (const [name, player] of players.entries()) {
      clone.set(name, { ...player });
    }
    return clone;
  }

  function restore(snapshot) {
    players = new Map();
    for (const [name, player] of snapshot.entries()) {
      players.set(name, { ...player });
    }
  }

  return { add, get, remove, count, allPlayers, copyState, restore };
}

module.exports = { createRegistry };
