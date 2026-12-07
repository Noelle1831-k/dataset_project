"use strict";

const { EngineError } = require("./parser");

const DEFAULTS = {
  LT: { hp: 60, attack: 16, armor: 2, range: 6, ammo: 4 },
  MT: { hp: 80, attack: 20, armor: 4, range: 5, ammo: 3 },
  HT: { hp: 100, attack: 26, armor: 7, range: 3, ammo: 2 },
};

function newState() {
  return {
    w: 0,
    h: 0,
    initialized: false,
    tanks: {},
    powers: {},
    destroyed: 0,
    team_kills: { A: 0, B: 0 },
    team_damage: { A: 0, B: 0 },
  };
}

function initialize(state, width, height) {
  state.w = width;
  state.h = height;
  state.initialized = true;
  state.tanks = {};
  state.powers = {};
  state.destroyed = 0;
  state.team_kills = { A: 0, B: 0 };
  state.team_damage = { A: 0, B: 0 };
}

function cloneState(state) {
  const tanks = {};
  const powers = {};
  Object.keys(state.tanks).forEach((id) => {
    tanks[id] = Object.assign({}, state.tanks[id]);
  });
  Object.keys(state.powers).forEach((id) => {
    powers[id] = Object.assign({}, state.powers[id]);
  });
  return {
    w: state.w,
    h: state.h,
    initialized: state.initialized,
    tanks,
    powers,
    destroyed: state.destroyed,
    team_kills: { A: state.team_kills.A, B: state.team_kills.B },
    team_damage: { A: state.team_damage.A, B: state.team_damage.B },
  };
}

function requireReady(state) {
  if (!state.initialized) {
    throw new EngineError("INIT");
  }
}

function makeTank(id, team, x, y, type) {
  const base = DEFAULTS[type];
  return {
    id,
    team,
    x,
    y,
    type,
    hp: base.hp,
    maxhp: base.hp,
    attack: base.attack,
    armor: base.armor,
    range: base.range,
    ammo: base.ammo,
    shield: 0,
    kills: 0,
    damage: 0,
  };
}

function addTank(state, tank) {
  state.tanks[tank.id] = tank;
}

function findTank(state, id) {
  return state.tanks[id];
}

function removeTank(state, id) {
  delete state.tanks[id];
}

function addPower(state, power) {
  state.powers[power.id] = power;
}

function findPower(state, id) {
  return state.powers[id];
}

function removePower(state, id) {
  delete state.powers[id];
}

function tankAt(state, x, y, ignoreId) {
  const ids = Object.keys(state.tanks);
  for (let i = 0; i < ids.length; i += 1) {
    const tank = state.tanks[ids[i]];
    if (tank.id !== ignoreId && tank.x === x && tank.y === y) {
      return tank;
    }
  }
  return undefined;
}

function powerAt(state, x, y) {
  const ids = Object.keys(state.powers);
  for (let i = 0; i < ids.length; i += 1) {
    const power = state.powers[ids[i]];
    if (power.x === x && power.y === y) {
      return power;
    }
  }
  return undefined;
}

function teamAlive(state, team) {
  return Object.keys(state.tanks).filter((id) => state.tanks[id].team === team).length;
}

function teamHpTotal(state) {
  return Object.keys(state.tanks).reduce((total, id) => total + state.tanks[id].hp, 0);
}

module.exports = {
  newState,
  initialize,
  cloneState,
  requireReady,
  makeTank,
  addTank,
  findTank,
  removeTank,
  addPower,
  findPower,
  removePower,
  tankAt,
  powerAt,
  teamAlive,
  teamHpTotal,
};
