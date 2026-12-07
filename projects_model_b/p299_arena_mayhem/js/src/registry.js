"use strict";

const { ALIVE, DOWN, clonePlayer } = require("./domain");

function createRegistry() {
  const players = new Map();
  const nameIndex = new Map();

  function containsId(id) {
    return players.has(id);
  }

  function containsName(name) {
    return nameIndex.has(name);
  }

  function get(id) {
    return players.get(id);
  }

  function add(player) {
    players.set(player.id, player);
    nameIndex.set(player.name, player.id);
  }

  function count() {
    return players.size;
  }

  function allPlayers() {
    const rows = Array.from(players.values());
    rows.sort((left, right) => left.id - right.id);
    return rows;
  }

  function countStatus(status) {
    let total = 0;
    for (const player of players.values()) {
      if (player.status === status) total += 1;
    }
    return total;
  }

  function aliveCount() {
    return countStatus(ALIVE);
  }

  function downCount() {
    return countStatus(DOWN);
  }

  function teamCount(team) {
    let total = 0;
    for (const player of players.values()) {
      if (player.team === team) total += 1;
    }
    return total;
  }

  function totalScore() {
    let total = 0;
    for (const player of players.values()) total += player.score;
    return total;
  }

  function snapshot() {
    return Array.from(players.values(), (player) => clonePlayer(player));
  }

  function restore(rows) {
    players.clear();
    nameIndex.clear();
    for (const row of rows) {
      const copy = clonePlayer(row);
      add(copy);
    }
  }

  return {
    containsId,
    containsName,
    get,
    add,
    count,
    allPlayers,
    aliveCount,
    downCount,
    teamCount,
    totalScore,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
