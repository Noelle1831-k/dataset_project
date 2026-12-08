"use strict";

function createRegistry() {
  const players = new Map();
  let registeredTotal = 0;
  let removedTotal = 0;
  let updateTotal = 0;

  function add(player) {
    if (players.has(player.name)) {
      return false;
    }
    players.set(player.name, player);
    registeredTotal += 1;
    return true;
  }

  function get(name) {
    return players.get(name) === undefined ? null : players.get(name);
  }

  function requirePlayer(name) {
    return get(name);
  }

  function remove(name) {
    const player = get(name);
    if (player !== null) {
      players.delete(name);
      removedTotal += 1;
    }
    return player;
  }

  function noteUpdate() {
    updateTotal += 1;
  }

  function size() {
    return players.size;
  }

  function names() {
    return Array.from(players.keys());
  }

  function allPlayers() {
    return Array.from(players.values());
  }

  function sportNames(sport) {
    return allPlayers().filter((player) => player.sport === sport);
  }

  return {
    add,
    get,
    require: requirePlayer,
    remove,
    noteUpdate,
    size,
    names,
    allPlayers,
    sportNames,
    counters: () => ({ registeredTotal, removedTotal, updateTotal }),
  };
}

module.exports = { createRegistry };
