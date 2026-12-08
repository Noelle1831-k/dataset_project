"use strict";
const { LexError } = require("./lexer");
const REP_MIN = 0;
const REP_MAX = 1000;

function validId(value) {
  return value.length >= 1 && value.length <= 8 && /^[A-Za-z0-9_-]+$/.test(value);
}

function createStaff(id, skill, wage) {
  return { id, skill, wage };
}

function createMenu(id, price, cost, quality) {
  return { id, price, cost, quality, sold: 0, revenue: 0, foodCost: 0 };
}

function makeStaff(id, skill, wage) {
  if (!validId(id)) throw new LexError("BAD_ARG");
  return createStaff(id, skill, wage);
}

function makeMenu(id, price, cost, quality) {
  if (!validId(id)) throw new LexError("BAD_ARG");
  if (cost > price) throw new LexError("POLICY");
  return createMenu(id, price, cost, quality);
}

function resetGame(budget, seats) {
  return {
    initialized: true, budget, seats, reputation: 500, tick: 0,
    revenue: 0, cost: 0, served: 0, turned: 0, staff: [], menu: [],
  };
}

function uninitializedGame() {
  const game = resetGame(0, 0);
  game.initialized = false;
  return game;
}

function clampReputation(value) {
  return Math.max(REP_MIN, Math.min(REP_MAX, value));
}

module.exports = { REP_MIN, REP_MAX, validId, createStaff, createMenu, makeStaff, makeMenu, resetGame, uninitializedGame, clampReputation };
