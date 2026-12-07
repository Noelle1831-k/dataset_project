"use strict";

const {
  BUILDING_COSTS, BUILDING_NAMES, MAX_BUILDING, MAX_TECH, MAX_TURNS,
  RESOURCE_CAP, UNIT_COSTS, UNIT_NAMES, bump, err, intInRange, keyword, validId,
} = require("./parser");
const { Kingdom } = require("./store");

const TECH_LIST = ["agriculture", "metallurgy", "logistics"];
const DEFENCE_ORDER = ["cavalry", "archer", "infantry"];

function cmdInit(store, hist, tokens) {
  if (tokens.length !== 6) {
    return [err("BAD_SYNTAX")];
  }
  const kid = tokens[1];
  if (!validId(kid)) {
    return [err("BAD_ARG")];
  }
  const values = [];
  for (let i = 2; i < 6; i += 1) {
    const parsed = intInRange(tokens[i], 0, RESOURCE_CAP);
    if (parsed.status !== "OK") {
      return [err(parsed.status)];
    }
    values.push(parsed.value);
  }
  if (store.has(kid)) {
    return [err("DUP_ID")];
  }
  hist.push("INIT", store);
  store.add(new Kingdom(kid, values[0], values[1], values[2], values[3]));
  return ["OK INIT " + kid];
}

function cmdBuild(store, hist, tokens) {
  if (tokens.length !== 4) {
    return [err("BAD_SYNTAX")];
  }
  const kid = tokens[1];
  if (!validId(kid)) {
    return [err("BAD_ARG")];
  }
  const realm = store.get(kid);
  if (realm === null) {
    return [err("NO_KINGDOM")];
  }
  const name = keyword(tokens[2]);
  if (BUILDING_NAMES.indexOf(name) < 0) {
    return [err("BAD_BUILDING")];
  }
  const parsed = intInRange(tokens[3], 1, MAX_BUILDING);
  if (parsed.status !== "OK") {
    return [err(parsed.status)];
  }
  const qty = parsed.value;
  if (realm.buildingCount(name) + qty > MAX_BUILDING) {
    return [err("CAPACITY")];
  }
  const cost = BUILDING_COSTS[name];
  const needGold = cost.gold * qty;
  const needWood = cost.wood * qty;
  const needStone = cost.stone * qty;
  if (realm.gold < needGold || realm.wood < needWood || realm.stone < needStone) {
    return [err("INSUFFICIENT")];
  }
  hist.push("BUILD", store);
  realm.gold -= needGold;
  realm.wood -= needWood;
  realm.stone -= needStone;
  realm.addBuilding(name, qty);
  return ["OK BUILD " + kid + " " + name + " " + realm.buildingCount(name)
    + " gold=" + realm.gold
    + " wood=" + realm.wood
    + " stone=" + realm.stone];
}

function cmdResearch(store, hist, tokens) {
  if (tokens.length !== 3) {
    return [err("BAD_SYNTAX")];
  }
  const kid = tokens[1];
  if (!validId(kid)) {
    return [err("BAD_ARG")];
  }
  const realm = store.get(kid);
  if (realm === null) {
    return [err("NO_KINGDOM")];
  }
  const tech = keyword(tokens[2]);
  if (TECH_LIST.indexOf(tech) < 0) {
    return [err("BAD_TECH")];
  }
  let level = realm.agriculture;
  if (tech === "metallurgy") {
    level = realm.metallurgy;
  } else if (tech === "logistics") {
    level = realm.logistics;
  }
  if (level >= MAX_TECH) {
    return [err("MAXED")];
  }
  const needGold = 20 * (level + 1);
  const needStone = 10 * (level + 1);
  if (realm.gold < needGold || realm.stone < needStone) {
    return [err("INSUFFICIENT")];
  }
  hist.push("RESEARCH", store);
  realm.gold -= needGold;
  realm.stone -= needStone;
  if (tech === "agriculture") {
    realm.agriculture += 1;
  } else if (tech === "metallurgy") {
    realm.metallurgy += 1;
  } else {
    realm.logistics += 1;
  }
  return ["OK RESEARCH " + kid + " " + tech + " level=" + (level + 1)
    + " gold=" + realm.gold + " stone=" + realm.stone];
}

function cmdRecruit(store, hist, tokens) {
  if (tokens.length !== 4) {
    return [err("BAD_SYNTAX")];
  }
  const kid = tokens[1];
  if (!validId(kid)) {
    return [err("BAD_ARG")];
  }
  const realm = store.get(kid);
  if (realm === null) {
    return [err("NO_KINGDOM")];
  }
  const name = keyword(tokens[2]);
  if (UNIT_NAMES.indexOf(name) < 0) {
    return [err("BAD_UNIT")];
  }
  const parsed = intInRange(tokens[3], 1, 100);
  if (parsed.status !== "OK") {
    return [err(parsed.status)];
  }
  const qty = parsed.value;
  if (name === "cavalry" && realm.barracks === 0) {
    return [err("NO_BARRACKS")];
  }
  if (realm.army() + qty > realm.armyCap()) {
    return [err("CAPACITY")];
  }
  const cost = UNIT_COSTS[name];
  const needGold = cost.gold * qty;
  const needFood = cost.food * qty;
  const needWood = cost.wood * qty;
  if (realm.gold < needGold || realm.food < needFood || realm.wood < needWood) {
    return [err("INSUFFICIENT")];
  }
  hist.push("RECRUIT", store);
  realm.gold -= needGold;
  realm.food -= needFood;
  realm.wood -= needWood;
  realm.addUnits(name, qty);
  return ["OK RECRUIT " + kid + " " + name + " " + qty
    + " army=" + realm.army()
    + " gold=" + realm.gold
    + " food=" + realm.food
    + " wood=" + realm.wood];
}

function battlePower(realm, infantry, archer, cavalry) {
  const base = 3 * infantry + 4 * archer + 6 * cavalry;
  return Math.floor(base * (100 + 5 * realm.metallurgy) / 100);
}

function defencePower(realm) {
  const base = 2 * realm.infantry + 3 * realm.archer + 5 * realm.cavalry
    + 4 * realm.walls + 2 * realm.territory;
  return Math.floor(base * (100 + 5 * realm.metallurgy) / 100);
}

function cmdAttack(store, hist, tokens) {
  if (tokens.length !== 6) {
    return [err("BAD_SYNTAX")];
  }
  const attackerId = tokens[1];
  const defenderId = tokens[2];
  const attacker = store.get(attackerId);
  const defender = store.get(defenderId);
  if (attacker === null || defender === null) {
    return [err("NO_KINGDOM")];
  }
  if (attackerId === defenderId) {
    return [err("SAME_KINGDOM")];
  }
  const committed = [];
  for (let i = 3; i < 6; i += 1) {
    const parsed = intInRange(tokens[i], 0, 1000000);
    if (parsed.status !== "OK") {
      return [err(parsed.status)];
    }
    committed.push(parsed.value);
  }
  const total = committed[0] + committed[1] + committed[2];
  if (total < 1) {
    return [err("BAD_ARG")];
  }
  if (attacker.infantry < committed[0] || attacker.archer < committed[1]
    || attacker.cavalry < committed[2]) {
    return [err("UNITS")];
  }
  const ap = battlePower(attacker, committed[0], committed[1], committed[2]);
  const dp = defencePower(defender);
  hist.push("ATTACK", store);
  attacker.infantry -= committed[0];
  attacker.archer -= committed[1];
  attacker.cavalry -= committed[2];
  let captured = 0;
  let lootGold = 0;
  let lootFood = 0;
  if (ap > dp) {
    const oldTerritory = defender.territory;
    captured = Math.floor(ap / (dp + 1));
    if (captured < 1) {
      captured = 1;
    }
    if (captured > oldTerritory - 1) {
      captured = oldTerritory - 1;
    }
    defender.territory -= captured;
    attacker.territory += captured;
    lootGold = Math.floor(defender.gold * captured / oldTerritory);
    lootFood = Math.floor(defender.food * captured / oldTerritory);
    defender.gold -= lootGold;
    defender.food -= lootFood;
    attacker.gold = bump(attacker.gold, lootGold);
    attacker.food = bump(attacker.food, lootFood);
    for (let i = 0; i < DEFENCE_ORDER.length; i += 1) {
      const name = DEFENCE_ORDER[i];
      const loss = Math.floor(defender.unitCount(name) * captured / oldTerritory);
      defender.removeUnits(name, loss);
    }
  }
  const outcome = ap > dp ? "WIN" : "LOSS";
  return ["BATTLE " + attackerId + " " + defenderId + " " + outcome
    + " ap=" + ap + " dp=" + dp
    + " captured=" + captured
    + " loot_gold=" + lootGold
    + " loot_food=" + lootFood
    + " gold=" + attacker.gold + " food=" + attacker.food];
}

function cmdTick(store, hist, tokens) {
  if (tokens.length !== 2) {
    return [err("BAD_SYNTAX")];
  }
  const parsed = intInRange(tokens[1], 1, MAX_TURNS);
  if (parsed.status !== "OK") {
    return [err(parsed.status)];
  }
  const turns = parsed.value;
  hist.push("TICK", store);
  const lines = [];
  let starved = 0;
  let step = 0;
  while (step < turns) {
    step += 1;
    const realms = store.all();
    for (let i = 0; i < realms.length; i += 1) {
      const realm = realms[i];
      realm.turn += 1;
      if (realm.turn % 5 === 0 && realm.territory < 25) {
        realm.territory += 1;
      }
      const gainGold = 2 + 2 * realm.mines + realm.metallurgy;
      const gainFood = 3 + 4 * realm.farms + 2 * realm.agriculture;
      const gainWood = 2 + 3 * realm.lumberyards;
      const gainStone = 1 + 2 * realm.mines;
      realm.gold = bump(realm.gold, gainGold);
      realm.food = bump(realm.food, gainFood);
      realm.wood = bump(realm.wood, gainWood);
      realm.stone = bump(realm.stone, gainStone);
      const upkeep = Math.floor(realm.army() / 2);
      if (realm.food >= upkeep) {
        realm.food -= upkeep;
        continue;
      }
      const shortage = upkeep - realm.food;
      realm.food = 0;
      const target = Math.floor(shortage / 2) + 1;
      let lost = 0;
      for (let k = 0; k < DEFENCE_ORDER.length; k += 1) {
        if (lost >= target) {
          break;
        }
        let take = target - lost;
        if (take > realm.unitCount(DEFENCE_ORDER[k])) {
          take = realm.unitCount(DEFENCE_ORDER[k]);
        }
        lost += realm.removeUnits(DEFENCE_ORDER[k], take);
      }
      if (lost > 0) {
        starved += 1;
        lines.push("FAMINE " + realm.kid + " lost=" + lost);
      }
    }
  }
  let goldTotal = 0;
  let foodTotal = 0;
  let armyTotal = 0;
  const finalRealms = store.all();
  for (let i = 0; i < finalRealms.length; i += 1) {
    goldTotal += finalRealms[i].gold;
    foodTotal += finalRealms[i].food;
    armyTotal += finalRealms[i].army();
  }
  lines.push("OK TICK " + turns + " kingdoms=" + store.count()
    + " starved=" + starved
    + " gold=" + goldTotal
    + " food=" + foodTotal
    + " army=" + armyTotal);
  return lines;
}

module.exports = {
  cmdInit, cmdBuild, cmdResearch, cmdRecruit, cmdAttack, cmdTick,
  battlePower, defencePower,
};
