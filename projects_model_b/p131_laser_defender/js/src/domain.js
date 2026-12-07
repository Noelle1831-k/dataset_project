"use strict";
// Domain state, enemy factories, and invariant constants.

const MAX_ENEMIES = 64;
const MAX_SNAPSHOTS = 32;
const HULL_LIMIT = 100;
const BARRIER_LIMIT = 100;
const CHARGE_LIMIT = 5;
const MODES = ["RAISE", "DEFLECT", "RECHARGE"];
const REPORTS = ["STATE", "SCORE", "STATS", "LANES", "LOG"];

function createEnemy(ident, hp, armor, lane, speed) {
  return { ident, hp, maxHp: hp, armor, lane, speed, distance: 12 + lane };
}

function cloneEnemy(enemy) {
  return { ...enemy };
}

function createState() {
  return {
    sector: "-", difficulty: 0, initialized: false, tick: 0, hull: HULL_LIMIT,
    barrier: 0, charges: 0, laser: 1, shieldLevel: 1, score: 0, kills: 0,
    breaches: 0, shots: 0, hits: 0, damage: 0, undoOps: 0, gameOver: false,
    enemies: [], totalSpawned: 0, totalRemoved: 0, deflects: 0, salvage: 0,
  };
}

function resetState(sector, difficulty) {
  const state = createState();
  state.sector = sector;
  state.difficulty = difficulty;
  state.initialized = true;
  return state;
}

function cloneState(state) {
  return { ...state, enemies: state.enemies.map(cloneEnemy) };
}

function isActive(state) {
  return state.initialized && !state.gameOver;
}

module.exports = { MAX_ENEMIES, MAX_SNAPSHOTS, HULL_LIMIT, BARRIER_LIMIT,
  CHARGE_LIMIT, MODES, REPORTS, createEnemy, createState, resetState, cloneState, isActive };
