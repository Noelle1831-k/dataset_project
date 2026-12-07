"use strict";

const { EngineError, expectArgs, parseId } = require("./parser");
const store = require("./store");

function queryTank(state, args) {
  expectArgs(args, 1);
  store.requireReady(state);
  const id = parseId(args[0]);
  const tank = store.findTank(state, id);
  if (tank === undefined) {
    throw new EngineError("NOTFOUND");
  }
  return `TANK ${tank.id} ${tank.team} ${tank.x} ${tank.y} ${tank.type} ` +
    `${tank.hp} ${tank.maxhp} ${tank.ammo} ${tank.shield} ` +
    `${tank.kills} ${tank.damage}`;
}

function selectTanks(state, team, type) {
  const selected = [];
  const ids = Object.keys(state.tanks);
  for (let i = 0; i < ids.length; i += 1) {
    const tank = state.tanks[ids[i]];
    if (team !== "ALL" && tank.team !== team) {
      continue;
    }
    if (type !== "ALL" && tank.type !== type) {
      continue;
    }
    selected.push(tank);
  }
  return selected;
}

module.exports = { queryTank, selectTanks };
