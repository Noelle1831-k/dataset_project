"use strict";

const { clonePlayer } = require("./domain");

function createRegistry() {
  const players = new Map();

  function add(player) {
    if (players.has(player.pid)) {
      return false;
    }
    players.set(player.pid, player);
    return true;
  }

  function get(pid) {
    return players.get(pid);
  }

  function remove(pid) {
    const player = players.get(pid);
    players.delete(pid);
    return player;
  }

  function allPlayers() {
    return Array.from(players.values());
  }

  function count() {
    return players.size;
  }

  function snapshot() {
    const copy = new Map();
    for (const [pid, player] of players.entries()) {
      copy.set(pid, clonePlayer(player));
    }
    return copy;
  }

  function restore(snapshotMap) {
    players.clear();
    for (const [pid, player] of snapshotMap.entries()) {
      players.set(pid, clonePlayer(player));
    }
  }

  function totals() {
    let goals = 0;
    let assists = 0;
    let saves = 0;
    for (const player of players.values()) {
      goals += player.goals;
      assists += player.assists;
      saves += player.saves;
    }
    return { goals, assists, saves };
  }

  return { add, get, remove, allPlayers, count, snapshot, restore, totals };
}

module.exports = { createRegistry };
