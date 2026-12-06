"use strict";

const { parseIntCode, validId, validKind } = require("./parser");
const {
  Structure,
  ARMY_LIMIT,
  BASE_TAX_GOLD,
  BASE_HARVEST_FOOD,
} = require("./store");

const UNIT_GOLD = 5;
const UNIT_FOOD = 2;
const UNIT_POWER = 2;
const RAID_TRIBUTE = 10;
const RAID_PROVISION = 5;
const RAID_DEFENCE = 2;

function doInit(state, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const values = [];
  for (let index = 0; index < args.length; index += 1) {
    const parsed = parseIntCode(args[index], 0, 1000000);
    if (parsed.code !== "") {
      return parsed.code;
    }
    values.push(parsed.value);
  }
  state.reset(values[0], values[1], values[2], values[3]);
  return "OK INIT " + values.join(" ");
}

function doBuild(state, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const sid = args[0];
  const kind = args[1];
  if (!validId(sid)) {
    return "ERR BAD_ID";
  }
  if (!validKind(kind)) {
    return "ERR UNKNOWN_KIND";
  }
  const costs = [];
  for (let index = 2; index < 6; index += 1) {
    const low = index < 5 ? 0 : 1;
    const high = index < 5 ? 100000 : 10000;
    const parsed = parseIntCode(args[index], low, high);
    if (parsed.code !== "") {
      return parsed.code;
    }
    costs.push(parsed.value);
  }
  if (state.has(sid)) {
    return "ERR DUP_ID";
  }
  if (state.atCapacity()) {
    return "ERR CAPACITY";
  }
  const goldCost = costs[0];
  const woodCost = costs[1];
  const stoneCost = costs[2];
  const income = costs[3];
  if (state.gold < goldCost || state.wood < woodCost || state.stone < stoneCost) {
    return "ERR INSUFFICIENT_RESOURCES";
  }
  state.gold -= goldCost;
  state.wood -= woodCost;
  state.stone -= stoneCost;
  const structure = new Structure(sid, kind, goldCost, woodCost, stoneCost, income, state.turn);
  state.insert(structure);
  const score = income * 100 + structure.totalCost() * 10 - (state.turn - structure.buildTurn);
  return "OK BUILD " + sid + " " + kind + " " + score;
}

function doRecruit(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const parsed = parseIntCode(args[0], 1, 100000);
  if (parsed.code !== "") {
    return parsed.code;
  }
  const units = parsed.value;
  if (state.army + units > ARMY_LIMIT) {
    return "ERR CAPACITY";
  }
  const goldCost = units * UNIT_GOLD;
  const foodCost = units * UNIT_FOOD;
  if (state.gold < goldCost || state.food < foodCost) {
    return "ERR INSUFFICIENT_RESOURCES";
  }
  state.gold -= goldCost;
  state.food -= foodCost;
  state.army += units;
  return "OK RECRUIT " + units + " " + state.army;
}

function doRaid(state, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  let parsed = parseIntCode(args[0], 0, 1000000);
  if (parsed.code !== "") {
    return parsed.code;
  }
  const target = parsed.value;
  parsed = parseIntCode(args[1], 1, 100000);
  if (parsed.code !== "") {
    return parsed.code;
  }
  const units = parsed.value;
  if (state.army === 0) {
    return "ERR NO_ARMY";
  }
  if (units > state.army) {
    return "ERR INSUFFICIENT_ARMY";
  }
  const attack = units * UNIT_POWER;
  if (attack >= target) {
    let losses = Math.floor(target / 4);
    if (losses > state.army) {
      losses = state.army;
    }
    state.army -= losses;
    state.gold += target * RAID_TRIBUTE;
    state.food += target * RAID_PROVISION;
    state.wins += 1;
    state.territories += 1;
    return "OK RAID WIN " + state.gold + " " + state.food + " " + state.army +
      " " + state.wins + " " + state.territories;
  }
  state.army -= units;
  const tribute = target * RAID_DEFENCE;
  state.gold = state.gold > tribute ? state.gold - tribute : 0;
  return "OK RAID LOSE " + state.gold + " " + state.army +
    " " + state.wins + " " + state.territories;
}

function applyIncome(state, structure) {
  if (structure.kind === "FARM") {
    state.food += structure.income;
  } else if (structure.kind === "MINE") {
    state.gold += structure.income;
  } else if (structure.kind === "LUMBER") {
    state.wood += structure.income;
  } else {
    state.stone += structure.income;
  }
}

function doTick(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const parsed = parseIntCode(args[0], 1, 1000);
  if (parsed.code !== "") {
    return parsed.code;
  }
  const targetTurn = state.turn + parsed.value;
  while (state.turn < targetTurn) {
    state.turn += 1;
    state.gold += BASE_TAX_GOLD;
    state.food += BASE_HARVEST_FOOD;
    const ids = state.orderedIds();
    for (let index = 0; index < ids.length; index += 1) {
      applyIncome(state, state.get(ids[index]));
    }
    const upkeep = Math.floor(state.army / 2);
    if (state.food >= upkeep) {
      state.food -= upkeep;
    } else {
      let shortage = upkeep - state.food;
      state.food = 0;
      if (shortage > state.army) {
        shortage = state.army;
      }
      state.army -= shortage;
    }
  }
  return "OK TICK " + state.turn + " " + state.gold + " " + state.food +
    " " + state.wood + " " + state.stone + " " + state.army;
}

module.exports = {
  UNIT_GOLD,
  UNIT_FOOD,
  UNIT_POWER,
  RAID_TRIBUTE,
  RAID_PROVISION,
  RAID_DEFENCE,
  doInit,
  doBuild,
  doRecruit,
  doRaid,
  applyIncome,
  doTick,
};
