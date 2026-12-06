"use strict";

const { Kingdom, BUILD_COSTS, UNIT_COSTS } = require("./store");

function pay(kingdom, gold, wood) {
  if (kingdom.gold < gold || kingdom.wood < wood) {
    return "ERR RESOURCE";
  }
  kingdom.gold -= gold;
  kingdom.wood -= wood;
  return null;
}

function addKingdom(store, kid, name, terrain, gold, food, wood, army) {
  if (store.get(kid) !== undefined) {
    return "ERR DUP";
  }
  if (Math.min(gold, food, wood, army) < 0) {
    return "ERR ARG";
  }
  store.add(new Kingdom(kid, name, terrain, gold, food, wood, army));
  return "OK ADD " + kid;
}

function build(store, kid, kind, count) {
  const kingdom = store.get(kid);
  if (kingdom === undefined) {
    return "ERR NOTFOUND";
  }
  if (!kingdom.alive) {
    return "ERR DEAD";
  }
  if (count < 1) {
    return "ERR ARG";
  }
  const cost = BUILD_COSTS[kind];
  const goldCost = cost[0] * count;
  const woodCost = cost[1] * count;
  const failure = pay(kingdom, goldCost, woodCost);
  if (failure !== null) {
    return failure;
  }
  if (kind === "FARM") {
    kingdom.farms += count;
  } else if (kind === "MINE") {
    kingdom.mines += count;
  } else if (kind === "MILL") {
    kingdom.mills += count;
  } else {
    kingdom.barracks += count;
  }
  return "OK BUILD " + kid + " " + kind + " " + count;
}

function train(store, kid, unit, units) {
  const kingdom = store.get(kid);
  if (kingdom === undefined) {
    return "ERR NOTFOUND";
  }
  if (!kingdom.alive) {
    return "ERR DEAD";
  }
  if (units < 1) {
    return "ERR ARG";
  }
  const cost = UNIT_COSTS[unit];
  const goldCost = cost[0] * units;
  const foodCost = cost[1] * units;
  const woodCost = cost[2] * units;
  if (kingdom.gold < goldCost || kingdom.food < foodCost || kingdom.wood < woodCost) {
    return "ERR RESOURCE";
  }
  kingdom.gold -= goldCost;
  kingdom.food -= foodCost;
  kingdom.wood -= woodCost;
  kingdom.army += cost[3] * units;
  return "OK TRAIN " + kid + " " + unit + " " + units;
}

function battle(store, attackerId, defenderId, units) {
  const attacker = store.get(attackerId);
  const defender = store.get(defenderId);
  if (attacker === undefined || defender === undefined) {
    return "ERR NOTFOUND";
  }
  if (attackerId === defenderId) {
    return "ERR SELF";
  }
  if (!attacker.alive || !defender.alive) {
    return "ERR DEAD";
  }
  if (units < 1) {
    return "ERR ARG";
  }
  if (attacker.army < units) {
    return "ERR ARMY";
  }
  const attackPower = Math.floor((units * attacker.mods()[4]) / 10000);
  const defensePower = defender.defense();
  store.battles += 1;
  if (attackPower > defensePower) {
    const lost = Math.floor((units * 3) / 10);
    attacker.army -= lost > 0 ? lost : 1;
    defender.army = Math.floor((defender.army * 7) / 10);
    const lootGold = Math.floor((defender.gold * 2) / 10);
    const lootFood = Math.floor((defender.food * 2) / 10);
    const lootWood = Math.floor((defender.wood * 2) / 10);
    defender.gold -= lootGold;
    defender.food -= lootFood;
    defender.wood -= lootWood;
    attacker.gold += lootGold;
    attacker.food += lootFood;
    attacker.wood += lootWood;
    let verdict = "WIN";
    if (defender.army <= 0) {
      defender.alive = false;
      attacker.prestige += 100;
      store.conquests += 1;
      verdict = "WIN CONQUER";
    }
    return "OK BATTLE " + attackerId + " " + defenderId + " " + verdict + " " + attackPower + " " + defensePower;
  }
  attacker.army -= units <= attacker.army ? units : attacker.army;
  defender.army = Math.floor((defender.army * 85) / 100);
  return "OK BATTLE " + attackerId + " " + defenderId + " LOSE " + attackPower + " " + defensePower;
}

function tick(store, turns) {
  if (turns < 1) {
    return "ERR ARG";
  }
  for (let turn = 0; turn < turns; turn += 1) {
    for (const kid of store.allIds()) {
      const kingdom = store.get(kid);
      if (!kingdom.alive) {
        continue;
      }
      const mods = kingdom.mods();
      kingdom.gold += Math.floor((kingdom.mines * 5 + 2) * mods[1] / 10000);
      kingdom.food += Math.floor((kingdom.farms * 6 + 3) * mods[0] / 10000);
      kingdom.wood += Math.floor((kingdom.mills * 4 + 2) * mods[2] / 10000);
      const upkeep = Math.floor(kingdom.army / 3);
      if (kingdom.food >= upkeep) {
        kingdom.food -= upkeep;
        continue;
      }
      kingdom.food = 0;
      kingdom.army = Math.floor((kingdom.army * 9) / 10);
    }
    store.tick += 1;
  }
  return "OK TICK " + store.tick;
}

module.exports = { addKingdom, build, train, battle, tick };
