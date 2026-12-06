"use strict";

const store = require("./store");
const analytics = require("./analytics");

function build(state, typeId) {
  if (state.structures.length >= store.MAX_STRUCTURES) {
    return "ERR LIMIT";
  }
  const cost = store.baseCost(typeId);
  if (state.metal < cost[0] || state.energy < cost[1]) {
    return "ERR RESOURCE";
  }
  if (state.food < cost[2] || state.science < cost[3]) {
    return "ERR RESOURCE";
  }
  state.metal -= cost[0];
  state.energy -= cost[1];
  state.food -= cost[2];
  state.science -= cost[3];
  const item = { id: state.nextId, type: typeId, level: 1 };
  state.nextId += 1;
  state.structures.push(item);
  return null;
}

function upgrade(state, structureId) {
  const item = store.findStructure(state, structureId);
  if (item === null) {
    return "ERR ID";
  }
  if (item.level >= store.MAX_LEVEL) {
    return "ERR MAX";
  }
  const base = store.baseCost(item.type);
  const cost = [base[0] * item.level, base[1] * item.level,
                base[2] * item.level, base[3] * item.level];
  if (state.metal < cost[0] || state.energy < cost[1]
      || state.food < cost[2] || state.science < cost[3]) {
    return "ERR RESOURCE";
  }
  state.metal -= cost[0];
  state.energy -= cost[1];
  state.food -= cost[2];
  state.science -= cost[3];
  item.level += 1;
  return null;
}

function demolish(state, structureId) {
  const item = store.findStructure(state, structureId);
  if (item === null) {
    return "ERR ID";
  }
  if (item.type === 0) {
    const remaining = store.totalCapacity(state) - 4 * item.level;
    if (remaining < state.pop) {
      return "ERR CAPACITY";
    }
  }
  const base = store.baseCost(item.type);
  state.metal = store.clamp(state.metal + Math.floor(base[0] * item.level / 2));
  state.energy = store.clamp(state.energy + Math.floor(base[1] * item.level / 2));
  state.food = store.clamp(state.food + Math.floor(base[2] * item.level / 2));
  state.science = store.clamp(state.science + Math.floor(base[3] * item.level / 2));
  state.structures = state.structures.filter((entry) => entry.id !== structureId);
  return null;
}

function advance(state, ticks) {
  for (let offset = 0; offset < ticks; offset += 1) {
    const nextTick = state.tick + 1;
    const rates = analytics.computeRates(state);
    let solar = rates.energy;
    let farm = rates.food;
    if (state.planet === "MARS" && nextTick % 5 === 0) {
      solar = Math.floor(solar / 2);
      state.alerts += 1;
    }
    if (state.planet === "EUROPA" && nextTick % 7 === 0) {
      farm = Math.floor(farm / 2);
      state.alerts += 1;
    }
    const available = state.energy + solar;
    let powered = false;
    if (available >= rates.energyCost) {
      state.energy = available - rates.energyCost;
      powered = true;
    } else {
      state.energy = 0;
      state.alerts += 1;
    }
    const farmOutput = powered ? farm : 0;
    const labFood = powered ? rates.foodCost : 0;
    state.food = store.clamp(state.food + farmOutput);
    const need = state.pop + labFood;
    if (state.food < need) {
      state.food = 0;
      if (state.pop > 0) {
        state.pop -= 1;
      }
      state.alerts += 1;
    } else {
      state.food -= need;
    }
    const capacity = store.totalCapacity(state);
    if (powered && state.food >= 3 && state.pop < capacity && nextTick % 2 === 0) {
      state.food -= 2;
      state.pop += 1;
    }
    if (powered) {
      state.metal = store.clamp(state.metal + rates.metal);
      state.science = store.clamp(state.science + rates.science);
    }
    state.tick = nextTick;
  }
  return null;
}

module.exports = { build, upgrade, demolish, advance };
