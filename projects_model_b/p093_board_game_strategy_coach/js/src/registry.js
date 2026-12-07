"use strict";

const { CAPACITY } = require("./domain");

function createRegistry() {
  const players = new Map();

  function clear() {
    players.clear();
  }

  function get(ident) {
    return players.get(ident) || null;
  }

  function add(player) {
    if (players.has(player.ident) || players.size >= CAPACITY) return false;
    players.set(player.ident, player);
    return true;
  }

  function put(player) {
    players.set(player.ident, player);
  }

  function remove(ident) {
    return players.delete(ident);
  }

  function values() {
    return Array.from(players.values());
  }

  function totalResources() {
    let total = 0;
    for (const player of players.values()) total += player.res;
    return total;
  }

  function count() {
    return players.size;
  }

  return { clear, get, add, put, remove, values, totalResources, count };
}

module.exports = { createRegistry };
