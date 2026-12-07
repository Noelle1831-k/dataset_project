"use strict";

// Fixed universe catalogs plus the mutable empire container.

const PLANETS = [
  [1, "Terra", 5, 20, 40],
  [2, "Mars", 8, 35, 60],
  [3, "Kepler", 14, 55, 90],
  [4, "Nova", 21, 80, 130],
  [5, "Orion", 30, 120, 200],
  [6, "Void", 42, 180, 300],
];

const SHIP_CLASSES = [
  ["SCOUT", 100, 20, 8],
  ["CRUISER", 250, 45, 20],
  ["HAULER", 180, 60, 5],
  ["DREADNOUGHT", 600, 120, 55],
];

const TECHS = [
  ["PROPULSION", 60, 2],
  ["WEAPONS", 90, 3],
  ["SHIELDS", 75, 15],
];

const MAX_SHIP_ID = 100000;

class Game {
  constructor() {
    this.ready = false;
    this.credits = 0;
    this.fuel = 0;
    this.tick = 0;
    this.ships = {};
    this.colonies = {};
    this.tech = { 1: 0, 2: 0, 3: 0 };
    this.past = [];
  }
}

function reset(game, credits, fuel) {
  game.ready = true;
  game.credits = credits;
  game.fuel = fuel;
  game.tick = 0;
  game.ships = {};
  game.colonies = {};
  game.tech = { 1: 0, 2: 0, 3: 0 };
  game.past = [];
}

function planet(pid) {
  for (let i = 0; i < PLANETS.length; i += 1) {
    if (PLANETS[i][0] === pid) {
      return PLANETS[i];
    }
  }
  return null;
}

function shipClass(index) {
  if (index < 0 || index >= SHIP_CLASSES.length) {
    return null;
  }
  return SHIP_CLASSES[index];
}

function techLevel(game, tid) {
  const value = game.tech[tid];
  return value === undefined ? 0 : value;
}

function power(game, ship) {
  const row = shipClass(ship.cls);
  return row[3] + techLevel(game, 2) * TECHS[1][2] + techLevel(game, 1) * TECHS[0][2];
}

function income(game) {
  let total = 0;
  for (const pid of Object.keys(game.colonies)) {
    const colony = game.colonies[pid];
    const row = planet(Number(pid));
    total += Math.floor((row[4] * colony.pop) / 100);
  }
  return total;
}

function totalPop(game) {
  let total = 0;
  for (const pid of Object.keys(game.colonies)) {
    total += game.colonies[pid].pop;
  }
  return total;
}

function totalPower(game) {
  let total = 0;
  for (const sid of Object.keys(game.ships)) {
    total += power(game, game.ships[sid]);
  }
  return total;
}

function snapshot(game) {
  const ships = {};
  for (const sid of Object.keys(game.ships)) {
    const ship = game.ships[sid];
    ships[sid] = { id: ship.id, cls: ship.cls, hull: ship.hull };
  }
  const colonies = {};
  for (const pid of Object.keys(game.colonies)) {
    const colony = game.colonies[pid];
    colonies[pid] = { pid: colony.pid, sid: colony.sid, pop: colony.pop };
  }
  return {
    credits: game.credits,
    fuel: game.fuel,
    tick: game.tick,
    ships: ships,
    colonies: colonies,
    tech: { 1: game.tech[1], 2: game.tech[2], 3: game.tech[3] },
  };
}

function restore(game, snap) {
  game.credits = snap.credits;
  game.fuel = snap.fuel;
  game.tick = snap.tick;
  game.ships = snap.ships;
  game.colonies = snap.colonies;
  game.tech = snap.tech;
}

module.exports = {
  PLANETS, SHIP_CLASSES, TECHS, MAX_SHIP_ID, Game,
  reset, planet, shipClass, techLevel, power, income,
  totalPop, totalPower, snapshot, restore,
};
