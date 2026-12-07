"use strict";

const { ACTIVE, clonePlayer } = require("./domain");

function createRegistry() {
  const players = [];

  function find(pid) {
    for (const player of players) {
      if (player.pid === pid) {
        return player;
      }
    }
    return null;
  }

  function add(player) {
    if (find(player.pid) !== null) {
      return false;
    }
    players.push(player);
    return true;
  }

  function remove(pid) {
    for (let index = 0; index < players.length; index += 1) {
      if (players[index].pid === pid) {
        return players.splice(index, 1)[0];
      }
    }
    return null;
  }

  function snapshot() {
    return players.map(clonePlayer);
  }

  function restore(saved) {
    players.length = 0;
    for (const player of saved) {
      players.push(clonePlayer(player));
    }
  }

  function activeCount() {
    let total = 0;
    for (const player of players) {
      if (player.status === ACTIVE) {
        total += 1;
      }
    }
    return total;
  }

  function downCount() {
    return players.length - activeCount();
  }

  function size() {
    return players.length;
  }

  return {
    add,
    activeCount,
    downCount,
    find,
    players,
    remove,
    restore,
    size,
    snapshot,
  };
}

module.exports = { createRegistry };
