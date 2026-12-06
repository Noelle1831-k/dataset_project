"use strict";

const store = require("./store");

const MAX_HISTORY = 64;

function cloneKingdom(kingdom) {
  return {
    kid: kingdom.kid,
    gold: kingdom.gold,
    food: kingdom.food,
    wood: kingdom.wood,
    stone: kingdom.stone,
    army: kingdom.army.slice(),
    buildings: kingdom.buildings.slice(),
    lands: kingdom.lands,
    terrain: kingdom.terrain,
    vassal: kingdom.vassal,
  };
}

function snapshot(app) {
  if (app.history.length >= MAX_HISTORY) {
    app.history.shift();
  }
  const kingdoms = app.kingdoms.map((kingdom) => cloneKingdom(kingdom));
  app.history.push({ tick: app.tick, kingdoms });
}

function undo(app) {
  if (app.history.length === 0) {
    return false;
  }
  const entry = app.history.pop();
  app.tick = entry.tick;
  app.kingdoms = entry.kingdoms;
  return true;
}

function clear(app) {
  app.history.length = 0;
}

function depth(app) {
  return app.history.length;
}

function cloneAppState(app) {
  return {
    tick: app.tick,
    kingdoms: app.kingdoms.map((kingdom) => cloneKingdom(kingdom)),
  };
}

module.exports = { MAX_HISTORY, cloneKingdom, snapshot, undo, clear, depth, cloneAppState };
