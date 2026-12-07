"use strict";
const { clonePlayer } = require("./domain");

function createRegistry() {
  let players = [];
  let index = Object.create(null);

  function clear() {
    players = [];
    index = Object.create(null);
  }

  function count() {
    return players.length;
  }

  function get(playerId) {
    return index[playerId] || undefined;
  }

  function add(player) {
    index[player.id] = player;
    players.push(player);
    return true;
  }

  function remove(playerId) {
    const player = index[playerId];
    if (player === undefined) {
      return undefined;
    }
    delete index[playerId];
    players = players.filter((item) => item.id !== playerId);
    return player;
  }

  function allPlayers() {
    return players.slice();
  }

  function snapshotPlayers() {
    return players.map((player) => clonePlayer(player));
  }

  function restore(snapshot) {
    clear();
    for (const player of snapshot) {
      add(clonePlayer(player));
    }
  }

  function totalSkill() {
    let total = 0;
    for (const player of players) {
      total += player.skill;
    }
    return total;
  }

  function roleCounts() {
    const counts = {};
    for (const player of players) {
      counts[player.role] = (counts[player.role] || 0) + 1;
    }
    return counts;
  }

  return { clear, count, get, add, remove, allPlayers, snapshotPlayers,
    restore, totalSkill, roleCounts };
}

module.exports = { createRegistry };
