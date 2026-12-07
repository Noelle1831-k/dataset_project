"use strict";

// Bounded undo stack storing full state snapshots.

const { MAX_HISTORY } = require("./parser");

class History {
  constructor() {
    this.frames = [];
  }

  clear() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push(state) {
    if (this.frames.length >= MAX_HISTORY) {
      this.frames.shift();
    }
    this.frames.push(state.clone());
    return true;
  }

  pop() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  rollback(state) {
    const frame = this.pop();
    if (frame === null) {
      return null;
    }
    state.inited = frame.inited;
    state.w = frame.w;
    state.h = frame.h;
    state.baseHp = frame.baseHp;
    state.baseMax = frame.baseMax;
    state.credits = frame.credits;
    state.tick = frame.tick;
    state.spawnIndex = frame.spawnIndex;
    state.nextEnemy = frame.nextEnemy;
    state.units = frame.units;
    state.enemies = frame.enemies;
    state.shots = frame.shots;
    state.hits = frame.hits;
    state.kills = frame.kills;
    state.leaks = frame.leaks;
    return state;
  }
}

module.exports = { History };
