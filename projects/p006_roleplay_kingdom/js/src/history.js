"use strict";

const { Structure } = require("./store");

const HISTORY_LIMIT = 512;

function capture(state) {
  const rows = [];
  for (let index = 0; index < state.structures.length; index += 1) {
    const structure = state.structures[index];
    rows.push([
      structure.sid,
      structure.kind,
      structure.goldCost,
      structure.woodCost,
      structure.stoneCost,
      structure.income,
      structure.buildTurn,
    ]);
  }
  return {
    gold: state.gold,
    food: state.food,
    wood: state.wood,
    stone: state.stone,
    turn: state.turn,
    army: state.army,
    wins: state.wins,
    territories: state.territories,
    rows,
  };
}

function restore(state, frame) {
  state.gold = frame.gold;
  state.food = frame.food;
  state.wood = frame.wood;
  state.stone = frame.stone;
  state.turn = frame.turn;
  state.army = frame.army;
  state.wins = frame.wins;
  state.territories = frame.territories;
  state.structures = [];
  for (let index = 0; index < frame.rows.length; index += 1) {
    const row = frame.rows[index];
    const structure = new Structure(row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
    state.insert(structure);
  }
}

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
    this.frames.push(capture(state));
    if (this.frames.length > HISTORY_LIMIT) {
      this.frames.shift();
    }
  }

  undo(state) {
    if (this.frames.length === 0) {
      return false;
    }
    const frame = this.frames.pop();
    restore(state, frame);
    return true;
  }
}

module.exports = { HISTORY_LIMIT, capture, restore, History };
