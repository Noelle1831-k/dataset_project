"use strict";

const analytics = require("./analytics");
const store = require("./store");

const OK = 0;
const ERR_ARG = 1;
const ERR_TYPE = 2;
const ERR_SLOT = 3;
const ERR_DUP = 4;
const ERR_RESOURCE = 5;
const ERR_NOTFOUND = 6;
const ERR_MAXLEVEL = 7;
const ERR_LIMIT = 8;

function build(town, id, typeKey, slot) {
  if (id <= 0 || id > 999999) {
    return ERR_ARG;
  }
  const index = store.typeIndex(typeKey);
  if (index < 0) {
    return ERR_TYPE;
  }
  if (slot < 1 || slot > store.MAX_SLOTS) {
    return ERR_SLOT;
  }
  if (store.findById(town, id) !== undefined ||
      store.findBySlot(town, slot) !== undefined) {
    return ERR_DUP;
  }
  const info = store.typeInfo(index);
  const cost = { gold: info.gold, wood: info.wood, mana: info.mana };
  if (!store.canAfford(town, cost)) {
    return ERR_RESOURCE;
  }
  town.gold -= cost.gold;
  town.wood -= cost.wood;
  town.mana -= cost.mana;
  town.buildings.push({ id, type: typeKey, slot, level: 1 });
  town.buildings.sort((left, right) => left.id - right.id);
  return OK;
}

function upgrade(town, id) {
  const item = store.findById(town, id);
  if (item === undefined) {
    return ERR_NOTFOUND;
  }
  if (item.level >= store.MAX_LEVEL) {
    return ERR_MAXLEVEL;
  }
  const info = store.typeInfo(item.type);
  const cost = store.scaleCost(info, item.level + 1);
  if (!store.canAfford(town, cost)) {
    return ERR_RESOURCE;
  }
  town.gold -= cost.gold;
  town.wood -= cost.wood;
  town.mana -= cost.mana;
  item.level += 1;
  return OK;
}

function demolish(town, id) {
  const item = store.findById(town, id);
  if (item === undefined) {
    return { code: ERR_NOTFOUND, refund: 0 };
  }
  const spent = store.totalSpent(item);
  const refund = Math.floor(spent.gold / 2) +
    Math.floor(spent.wood / 2) + Math.floor(spent.mana / 2);
  town.buildings = town.buildings.filter((value) => value.id !== id);
  town.gold += Math.floor(spent.gold / 2);
  town.wood += Math.floor(spent.wood / 2);
  town.mana += Math.floor(spent.mana / 2);
  return { code: OK, refund };
}

function tick(town, turns) {
  if (turns <= 0 || turns > 1000) {
    return { code: ERR_ARG, town: null };
  }
  if (town.turn + turns > town.maxTurn) {
    return { code: ERR_LIMIT, town: null };
  }
  const trial = store.cloneTown(town);
  for (let step = 0; step < turns; step += 1) {
    trial.happiness = analytics.happinessValue(trial);
    if (trial.happiness >= 60 && trial.population < store.capacity(trial)) {
      trial.population += 1;
    } else if (trial.happiness < 40 && trial.population > 1) {
      trial.population -= 1;
    }
    trial.happiness = analytics.happinessValue(trial);
    let upkeep = 0;
    let grossGold = 0;
    let grossMana = 0;
    for (const item of trial.buildings) {
      const info = store.typeInfo(item.type);
      upkeep += item.level;
      grossGold += info.outGold * item.level;
      grossMana += info.outMana * item.level;
    }
    if (trial.wood < upkeep) {
      return { code: ERR_RESOURCE, town: null };
    }
    const multiplier = 50 + trial.happiness;
    trial.gold += Math.floor(grossGold * multiplier / 100);
    trial.mana += grossMana;
    trial.wood -= upkeep;
    trial.turn += 1;
    if (trial.population > trial.peakPop) {
      trial.peakPop = trial.population;
    }
  }
  town.gold = trial.gold;
  town.wood = trial.wood;
  town.mana = trial.mana;
  town.turn = trial.turn;
  town.population = trial.population;
  town.happiness = trial.happiness;
  town.peakPop = trial.peakPop;
  return { code: OK, town: trial };
}

module.exports = {
  OK, ERR_ARG, ERR_TYPE, ERR_SLOT, ERR_DUP, ERR_RESOURCE,
  ERR_NOTFOUND, ERR_MAXLEVEL, ERR_LIMIT, build, upgrade, demolish, tick,
};
