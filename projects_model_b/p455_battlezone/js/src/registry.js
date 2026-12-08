"use strict";

const { cloneTank } = require("./domain");

function createRegistry() {
  let size = null;
  let turn = 0;
  let tanks = {};

  function reset(nextSize) {
    size = nextSize;
    turn = 0;
    tanks = {};
  }

  function isReady() {
    return size !== null;
  }

  function add(tank) {
    tanks[tank.ident] = tank;
  }

  function get(ident) {
    return Object.prototype.hasOwnProperty.call(tanks, ident) ? tanks[ident] : undefined;
  }

  function all() {
    return Object.keys(tanks).sort().map((key) => tanks[key]);
  }

  function alive() {
    return all().filter((tank) => tank.alive);
  }

  function count() {
    return Object.keys(tanks).length;
  }

  function snapshot() {
    const copied = {};
    for (const key of Object.keys(tanks)) copied[key] = cloneTank(tanks[key]);
    return { size, turn, tanks: copied };
  }

  function restore(state) {
    size = state.size;
    turn = state.turn;
    tanks = {};
    for (const key of Object.keys(state.tanks)) tanks[key] = cloneTank(state.tanks[key]);
  }

  function advance() {
    turn += 1;
    return turn;
  }

  return { reset, isReady, add, get, all, alive, count, snapshot, restore,
    advance, getSize: () => size, getTurn: () => turn };
}

module.exports = { createRegistry };
