"use strict";

const TEAMS = ["RED", "BLUE"];
const STATUS = Object.freeze({
  OK: 0,
  BAD_ARG: 1,
  NOT_FOUND: 2,
  EMPTY: 3,
});

function createWorld(overrides = {}) {
  // Build a complete mutable board header with explicit defaults.
  return Object.assign({
    rows: 5,
    cols: 5,
    budget: 100,
    limit: 10,
    goal_r: 0,
    goal_c: 0,
    energy: 100,
    tick: 0,
    claimed_by: "",
    claimed_team: "",
    ready: false,
  }, overrides);
}

function createUnit(uid, team, r, c, power, cost, moves = 0, claimed = 0) {
  return { uid, team, r, c, power, cost, moves, claimed };
}

function inBounds(world, r, c) {
  return r >= 0 && r < world.rows && c >= 0 && c < world.cols;
}

function unitScore(unit, world) {
  // Scores stay exact integers and are clamped before rendering.
  const distance = Math.abs(unit.r - world.goal_r) + Math.abs(unit.c - world.goal_c);
  const raw = unit.power * 100 + (unit.claimed ? 1000 : 0) - distance * 5;
  return raw > 0 ? raw : 0;
}

function validUnitFields(team, r, c, power, cost) {
  if (!TEAMS.includes(team)) {
    return STATUS.BAD_ARG;
  }
  if (power < 0 || power > 10000 || cost < 0 || cost > 1000 || r < 0 || c < 0) {
    return STATUS.BAD_ARG;
  }
  return STATUS.OK;
}

module.exports = {
  TEAMS,
  STATUS,
  createWorld,
  createUnit,
  inBounds,
  unitScore,
  validUnitFields,
};
