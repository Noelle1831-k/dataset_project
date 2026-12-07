"use strict";

const DEFAULT_CAPACITY = 1000;

function newPlayer(pid, name, skill, form, exp, strategy) {
  return {
    pid: pid,
    name: name,
    skill: skill,
    form: form,
    exp: exp,
    strategy: strategy,
    games: 0,
    residual: 0,
    actualSum: 0,
  };
}

function newStore() {
  return { capacity: 0, initialized: false, players: [] };
}

function resetStore(store, capacity) {
  store.capacity = capacity;
  store.initialized = true;
  store.players = [];
  return store;
}

function findIndex(store, pid) {
  let index = 0;
  while (index < store.players.length) {
    if (store.players[index].pid === pid) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function findPlayer(store, pid) {
  const index = findIndex(store, pid);
  if (index < 0) {
    return null;
  }
  return store.players[index];
}

function hasPlayer(store, pid) {
  return findIndex(store, pid) >= 0;
}

function ensureCapacity(store) {
  return store.players.length < store.capacity;
}

function playerSnapshot(player) {
  return Object.assign({}, player);
}

function restorePlayer(store, index, snapshot) {
  store.players[index] = Object.assign({}, snapshot);
}

function removePlayer(store, pid) {
  const index = findIndex(store, pid);
  if (index < 0) {
    return false;
  }
  store.players.splice(index, 1);
  return true;
}

function totalGames(store) {
  let total = 0;
  for (const player of store.players) {
    total += player.games;
  }
  return total;
}

function totalActual(store) {
  let total = 0;
  for (const player of store.players) {
    total += player.actualSum;
  }
  return total;
}

function playerCount(store) {
  return store.players.length;
}

module.exports = {
  DEFAULT_CAPACITY,
  newPlayer,
  newStore,
  resetStore,
  findIndex,
  findPlayer,
  hasPlayer,
  ensureCapacity,
  playerSnapshot,
  restorePlayer,
  removePlayer,
  totalGames,
  totalActual,
  playerCount,
};
