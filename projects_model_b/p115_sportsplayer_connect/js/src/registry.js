"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = {};

  function add(athlete) {
    if (Object.prototype.hasOwnProperty.call(items, athlete.id)) {
      return "EXISTS";
    }
    items[athlete.id] = athlete;
    return undefined;
  }

  function get(aid) {
    return items[aid];
  }

  function remove(aid) {
    if (!Object.prototype.hasOwnProperty.call(items, aid)) {
      return false;
    }
    delete items[aid];
    return true;
  }

  function all() {
    return Object.keys(items).map(Number).sort((a, b) => a - b)
      .map((key) => items[key]);
  }

  function count() {
    return Object.keys(items).length;
  }

  function totalMatches() {
    return all().reduce((total, athlete) => total + athlete.matches, 0);
  }

  function sportsCount() {
    const seen = {};
    for (const athlete of all()) {
      seen[athlete.sport] = true;
    }
    return Object.keys(seen).length;
  }

  function snapshot() {
    const state = {};
    for (const key of Object.keys(items)) {
      state[key] = domain.copyAthlete(items[key]);
    }
    return state;
  }

  function restore(state) {
    for (const key of Object.keys(items)) {
      delete items[key];
    }
    for (const key of Object.keys(state)) {
      items[key] = state[key];
    }
  }

  return { add, get, remove, all, count, totalMatches, sportsCount,
    snapshot, restore };
}

module.exports = { createRegistry };
