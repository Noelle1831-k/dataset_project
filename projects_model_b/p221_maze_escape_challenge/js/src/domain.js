"use strict";

const WALL = 1;
const FLOOR = 2;
const TRAP = 3;
const EXIT = 4;
const ACTIVE = "ACTIVE";
const ESCAPED = "ESCAPED";
const EXHAUSTED = "EXHAUSTED";

function levelHeight(level) {
  return 7 + ((level - 1) % 3);
}

function levelWidth(level) {
  return 8 + ((level - 1) % 4);
}

function createRun(runId, level, budget) {
  const height = levelHeight(level);
  const width = levelWidth(level);
  return {
    runId, level, height, width, budget,
    posR: 0, posC: 0, energy: budget, steps: 0, traps: 0, status: ACTIVE,
  };
}

function exitRow(run) {
  return run.height - 1;
}

function exitCol(run) {
  return run.width - 1;
}

function inBounds(run, row, col) {
  return row >= 0 && row < run.height && col >= 0 && col < run.width;
}

function onCorridor(run, row, col) {
  return row === 0 ||
    (col === run.width - 2 && row >= 1) ||
    (row === run.height - 1 && col >= run.width - 2);
}

function rawTile(run, row, col) {
  if (onCorridor(run, row, col)) {
    return (row * 31 + col * 17 + run.level * 19) % 23 === 0 ? TRAP : FLOOR;
  }
  if (row === 0 || col === 0 || row === run.height - 1 || col === run.width - 1) {
    return WALL;
  }
  return (row * 11 + col * 7 + run.level * 5) % 9 >= 6 ? FLOOR : WALL;
}

function tileType(run, row, col) {
  if (!inBounds(run, row, col)) {
    return null;
  }
  if (row === 0 && col === 0) {
    return "START";
  }
  if (row === exitRow(run) && col === exitCol(run)) {
    return "EXIT";
  }
  const tile = rawTile(run, row, col);
  return { [WALL]: "WALL", [FLOOR]: "FLOOR", [TRAP]: "TRAP" }[tile];
}

function snapshot(run) {
  return {
    posR: run.posR, posC: run.posC, energy: run.energy,
    steps: run.steps, traps: run.traps, status: run.status,
  };
}

function restore(run, saved) {
  run.posR = saved.posR;
  run.posC = saved.posC;
  run.energy = saved.energy;
  run.steps = saved.steps;
  run.traps = saved.traps;
  run.status = saved.status;
  return run;
}

module.exports = {
  WALL, FLOOR, TRAP, EXIT, ACTIVE, ESCAPED, EXHAUSTED,
  levelHeight, levelWidth, createRun, exitRow, exitCol, inBounds,
  onCorridor, rawTile, tileType, snapshot, restore,
};
