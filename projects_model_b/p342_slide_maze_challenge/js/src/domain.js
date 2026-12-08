"use strict";

const ACTIVE = "ACTIVE";
const CLEARED = "CLEARED";
const TRAPPED = "TRAPPED";
const STATUSES = [ACTIVE, CLEARED, TRAPPED];
const DIRECTIONS = { U: [0, -1], D: [0, 1], L: [-1, 0], R: [1, 0] };

class DomainError extends Error {
  constructor(detail) {
    super(detail || "domain");
    this.code = "DOMAIN";
  }
}

function coordKey(pos) {
  // Serialize a coordinate for Set membership and duplicate detection.
  return `${pos[0]}:${pos[1]}`;
}

function buildLevel(levelId, width, height, start, exitPos, walls, traps, stars) {
  // Validate every placement invariant before freezing the geometry.
  if (!levelId || levelId.length > 16 || /[=,:]/.test(levelId)) {
    throw new DomainError("level id");
  }
  if (!(width >= 2 && width <= 12 && height >= 2 && height <= 12)) {
    throw new DomainError("board size");
  }
  const inside = (pos) => pos[0] >= 0 && pos[0] < width && pos[1] >= 0 && pos[1] < height;
  if (!inside(start) || !inside(exitPos)) {
    throw new DomainError("coordinate");
  }
  if (start[0] === exitPos[0] && start[1] === exitPos[1]) {
    throw new DomainError("start equals exit");
  }
  const wallSet = new Set(walls.map(coordKey));
  const trapSet = new Set(traps.map(coordKey));
  const starSet = new Set(stars.map(coordKey));
  if (wallSet.size !== walls.length || trapSet.size !== traps.length) {
    throw new DomainError("duplicate wall or trap");
  }
  if (starSet.size !== stars.length) {
    throw new DomainError("duplicate star");
  }
  for (const group of [walls, traps, stars]) {
    for (const pos of group) {
      if (!inside(pos)) {
        throw new DomainError("coordinate");
      }
    }
  }
  for (const key of wallSet) {
    if (trapSet.has(key)) {
      throw new DomainError("wall trap overlap");
    }
  }
  const startKey = coordKey(start);
  const exitKey = coordKey(exitPos);
  if (wallSet.has(startKey) || trapSet.has(startKey)) {
    throw new DomainError("bad start");
  }
  if (wallSet.has(exitKey) || trapSet.has(exitKey)) {
    throw new DomainError("bad exit");
  }
  for (const key of starSet) {
    if (wallSet.has(key) || trapSet.has(key) || key === startKey || key === exitKey) {
      throw new DomainError("bad star");
    }
  }
  return { levelId, width, height, start, exit: exitPos, walls: wallSet, traps: trapSet, stars: starSet };
}

function newRun(level, runId) {
  return {
    level,
    runId,
    pos: [level.start[0], level.start[1]],
    status: ACTIVE,
    ticks: 0,
    moves: 0,
    collected: new Set(),
    finalized: false,
  };
}

function stateSnapshot(state) {
  // Copy mutable fields so journal entries never alias live state.
  return {
    pos: [state.pos[0], state.pos[1]],
    status: state.status,
    ticks: state.ticks,
    moves: state.moves,
    collected: new Set(state.collected),
    finalized: state.finalized,
  };
}

function restoreSnapshot(state, snapshot) {
  state.pos = [snapshot.pos[0], snapshot.pos[1]];
  state.status = snapshot.status;
  state.ticks = snapshot.ticks;
  state.moves = snapshot.moves;
  state.collected = new Set(snapshot.collected);
  state.finalized = snapshot.finalized;
}

module.exports = {
  ACTIVE, CLEARED, TRAPPED, STATUSES, DIRECTIONS, DomainError,
  coordKey, buildLevel, newRun, stateSnapshot, restoreSnapshot,
};
