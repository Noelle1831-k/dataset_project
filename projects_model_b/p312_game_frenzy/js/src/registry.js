"use strict";

// Indexed fighter repository with aggregate counters and detached snapshots.
const { clonePlayer } = require("./domain");

function createRegistry() {
  const players = new Map();
  let tick = 0;

  function reset() {
    players.clear();
    tick = 0;
  }

  function add(player) {
    if (players.has(player.pid)) {
      return "DUP_ID";
    }
    players.set(player.pid, player);
    return null;
  }

  function find(pid) {
    return players.get(pid) || null;
  }

  function count() {
    return players.size;
  }

  function aliveCount() {
    let total = 0;
    for (const player of players.values()) {
      if (player.hp > 0) {
        total += 1;
      }
    }
    return total;
  }

  function totalKos() {
    let total = 0;
    for (const player of players.values()) {
      total += player.kos;
    }
    return total;
  }

  function ordered() {
    return Array.from(players.values())
      .sort((left, right) => left.pid < right.pid ? -1
        : left.pid > right.pid ? 1 : 0);
  }

  function snapshot() {
    const saved = new Map();
    for (const [pid, player] of players) {
      saved.set(pid, clonePlayer(player));
    }
    return { tick, players: saved };
  }

  function restore(frame) {
    tick = frame.tick;
    players.clear();
    for (const [pid, player] of frame.players) {
      players.set(pid, clonePlayer(player));
    }
  }

  function getTick() {
    return tick;
  }

  function advance(amount) {
    tick += amount;
  }

  return { reset, add, find, count, aliveCount, totalKos, ordered,
    snapshot, restore, getTick, advance };
}

module.exports = { createRegistry };
