"use strict";

const { restoreAthlete } = require("./domain");
const STARTING_BUDGET = 100000;

function createRegistry() {
  let budget = STARTING_BUDGET;
  const players = new Map();

  function has(ident) {
    return players.has(ident);
  }

  function add(athlete) {
    if (players.has(athlete.ident)) return false;
    players.set(athlete.ident, athlete);
    return true;
  }

  function get(ident) {
    return players.get(ident);
  }

  function remove(ident) {
    const player = players.get(ident);
    if (player === undefined) return undefined;
    players.delete(ident);
    return player;
  }

  function all() {
    return Array.from(players.keys())
      .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0))
      .map((key) => players.get(key));
  }

  function snapshot() {
    const rows = all().map((player) => player.asTuple());
    return { budget, rows };
  }

  function restore(state) {
    budget = state.budget;
    players.clear();
    for (const row of state.rows) players.set(row[0], restoreAthlete(row));
  }

  return {
    has, add, get, remove, all, snapshot, restore,
    size: () => players.size,
    getBudget: () => budget,
    credit: (amount) => { budget += amount; },
    debit: (amount) => { budget -= amount; },
    setBudget: (value) => { budget = value; },
  };
}

module.exports = { STARTING_BUDGET, createRegistry };
