"use strict";

const { MAX_ARROWS, RUNNING, validCell, createArrow } = require("./domain");

function cellKey(x, y) {
  return x + "," + y;
}

function createRegistry() {
  const state = {
    active: false,
    size: 0,
    start: [0, 0],
    goal: [0, 0],
    pos: [0, 0],
    ticks: 0,
    steps: 0,
    status: RUNNING,
    arrows: new Map(),
    walls: new Map(),
  };

  function reset(size, start, goal) {
    state.active = true;
    state.size = size;
    state.start = [start[0], start[1]];
    state.goal = [goal[0], goal[1]];
    state.pos = [start[0], start[1]];
    state.ticks = 0;
    state.steps = 0;
    state.status = RUNNING;
    state.arrows = new Map();
    state.walls = new Map();
  }

  function inBounds(x, y) {
    return validCell(state.size, x, y);
  }

  function arrowAt(x, y) {
    for (const arrow of state.arrows.values()) {
      if (arrow.x === x && arrow.y === y) {
        return arrow;
      }
    }
    return null;
  }

  function addArrow(arrow) {
    if (state.arrows.size >= MAX_ARROWS) {
      return false;
    }
    state.arrows.set(arrow.ident, arrow);
    return true;
  }

  function removeArrow(ident) {
    return state.arrows.delete(ident);
  }

  function arrowCount() {
    return state.arrows.size;
  }

  function wallCount() {
    return state.walls.size;
  }

  function sortedArrows() {
    return Array.from(state.arrows.values()).sort((a, b) => {
      if (a.ident < b.ident) {
        return -1;
      }
      if (a.ident > b.ident) {
        return 1;
      }
      return 0;
    });
  }

  function snapshot() {
    const arrows = [];
    for (const arrow of state.arrows.values()) {
      arrows.push([arrow.ident, arrow.x, arrow.y, arrow.dir]);
    }
    return {
      active: state.active,
      size: state.size,
      start: state.start.slice(),
      goal: state.goal.slice(),
      pos: state.pos.slice(),
      ticks: state.ticks,
      steps: state.steps,
      status: state.status,
      arrows,
      walls: Array.from(state.walls.keys()),
    };
  }

  function restore(snap) {
    state.active = snap.active;
    state.size = snap.size;
    state.start = snap.start.slice();
    state.goal = snap.goal.slice();
    state.pos = snap.pos.slice();
    state.ticks = snap.ticks;
    state.steps = snap.steps;
    state.status = snap.status;
    state.arrows = new Map();
    for (const [ident, x, y, dir] of snap.arrows) {
      state.arrows.set(ident, createArrow(ident, x, y, dir));
    }
    state.walls = new Map();
    for (const key of snap.walls) {
      state.walls.set(key, true);
    }
    return state;
  }

  return {
    state,
    reset,
    inBounds,
    arrowAt,
    addArrow,
    removeArrow,
    arrowCount,
    wallCount,
    sortedArrows,
    snapshot,
    restore,
    cellKey,
  };
}

module.exports = { createRegistry, cellKey };
