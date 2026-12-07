"use strict";

const { makeBuilding } = require("./domain");

function createRegistry() {
  const state = {
    active: false, turn: 0, gold: 0, food: 0, army: 0,
    buildings: {}, raids: 0, wins: 0, losses: 0, alerts: 0,
  };

  function reset(gold, food, army) {
    state.active = true;
    state.turn = 0;
    state.gold = gold;
    state.food = food;
    state.army = army;
    state.buildings = {};
    state.raids = 0;
    state.wins = 0;
    state.losses = 0;
    state.alerts = 0;
  }

  function lookup(buildId) {
    return state.buildings[buildId];
  }

  function add(buildId, kind) {
    const building = makeBuilding(buildId, kind, state.turn);
    state.buildings[buildId] = building;
    return building;
  }

  function ordered() {
    return Object.keys(state.buildings).sort().map((key) => state.buildings[key]);
  }

  function count() {
    return Object.keys(state.buildings).length;
  }

  function typeCount(kind) {
    return Object.values(state.buildings).filter((item) => item.type === kind).length;
  }

  function barracksCount() {
    return typeCount("barracks");
  }

  function totalLevels() {
    return Object.values(state.buildings).reduce((total, item) => total + item.level, 0);
  }

  function snapshot() {
    const buildings = ordered().map((item) => ({ ...item }));
    return {
      turn: state.turn, gold: state.gold, food: state.food, army: state.army,
      buildings, raids: state.raids, wins: state.wins, losses: state.losses, alerts: state.alerts,
    };
  }

  function load(snap) {
    state.active = true;
    state.turn = snap.turn;
    state.gold = snap.gold;
    state.food = snap.food;
    state.army = snap.army;
    state.raids = snap.raids;
    state.wins = snap.wins;
    state.losses = snap.losses;
    state.alerts = snap.alerts;
    state.buildings = {};
    for (const item of snap.buildings) state.buildings[item.id] = { ...item };
  }

  return {
    state, reset, lookup, add, ordered, count, typeCount, barracksCount,
    totalLevels, snapshot, load,
  };
}

module.exports = { createRegistry };
