"use strict";

const parser = require("./parser");
const store = require("./store");
const query = require("./query");

function meanDanger(state) {
  if (state.n < 1) {
    return 0;
  }
  return Math.floor(query.dangerSum(state) / state.n);
}

function clearedPercent(state) {
  if (state.n < 1) {
    return 0;
  }
  return Math.floor((store.countCleared(state) * 100) / state.n);
}

function cmdStats(state, hist, args) {
  if (!parser.arityOk(args, 0)) {
    return ["ERR SYNTAX"];
  }
  if (state.n < 1) {
    return ["ERR STATE"];
  }
  const mean = meanDanger(state);
  const median = query.medianDanger(state);
  const top = query.topHeroId(state);
  const alive = query.aliveCount(state);
  const cleared = store.countCleared(state);
  const hpTotal = store.livingHp(state);
  const density = clearedPercent(state);
  return ["STATS chambers=" + state.n + " cleared=" + cleared + " loot=" +
    state.lootTotal + " alive=" + alive + " mean=" + mean + " median=" + median +
    " top=" + top + " hp=" + hpTotal + " density=" + density];
}

module.exports = { meanDanger, clearedPercent, cmdStats };
