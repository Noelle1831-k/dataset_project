"use strict";

const { Building, COST, MAX_BUILDINGS, MAX_LEVEL, YIELD } = require("./store");
const { clampNonneg } = require("./parser");

function canPay(kingdom, gold, food, stone) {
  if (kingdom.gold < gold) {
    return false;
  }
  if (kingdom.food < food) {
    return false;
  }
  if (kingdom.stone < stone) {
    return false;
  }
  return true;
}

function pay(kingdom, gold, food, stone) {
  kingdom.gold -= gold;
  kingdom.food -= food;
  kingdom.stone -= stone;
}

function build(kingdom, name, kind) {
  if (kingdom.buildings.length >= MAX_BUILDINGS) {
    return "RANGE";
  }
  const cost = COST[kind];
  if (!canPay(kingdom, cost[0], cost[1], cost[2])) {
    return "RESOURCE";
  }
  pay(kingdom, cost[0], cost[1], cost[2]);
  kingdom.add(new Building(name, kind, 1, cost[0], cost[1], cost[2]));
  return null;
}

function upgradeCost(building) {
  const base = COST[building.kind];
  return [base[0] * building.level, base[1] * building.level, base[2] * building.level];
}

function upgrade(kingdom, name) {
  const index = kingdom.find(name);
  if (index < 0) {
    return "MISSING";
  }
  const building = kingdom.buildings[index];
  if (building.level >= MAX_LEVEL) {
    return "MAXLEVEL";
  }
  const cost = upgradeCost(building);
  if (!canPay(kingdom, cost[0], cost[1], cost[2])) {
    return "RESOURCE";
  }
  pay(kingdom, cost[0], cost[1], cost[2]);
  building.invGold += cost[0];
  building.invFood += cost[1];
  building.invStone += cost[2];
  building.level += 1;
  return null;
}

function demolish(kingdom, name) {
  const index = kingdom.find(name);
  if (index < 0) {
    return "MISSING";
  }
  const building = kingdom.removeAt(index);
  kingdom.gold += Math.floor(building.invGold / 2);
  kingdom.food += Math.floor(building.invFood / 2);
  kingdom.stone += Math.floor(building.invStone / 2);
  return null;
}

function advanceOne(kingdom) {
  kingdom.tick += 1;
  for (const building of kingdom.buildings) {
    const out = YIELD[building.kind];
    kingdom.gold += out[0] * building.level;
    kingdom.food += out[1] * building.level;
    kingdom.stone += out[2] * building.level;
    kingdom.prestige += out[3] * building.level;
    kingdom.defense += out[4] * building.level;
    kingdom.army += out[5] * building.level;
  }
  const upkeep = kingdom.levelTotal() + Math.floor(kingdom.army / 5);
  kingdom.food -= upkeep;
  if (kingdom.food < 0) {
    kingdom.food = 0;
    kingdom.prestige = clampNonneg(kingdom.prestige - 2);
  }
  const current = kingdom.tick;
  if (current % 7 === 0) {
    kingdom.food += 12 + 4 * kingdom.countKind("farm");
  }
  if (current % 11 === 0) {
    const threat = 8 + Math.floor(current / 11) * 3;
    if (kingdom.defense >= threat) {
      kingdom.prestige += 5;
    } else {
      kingdom.gold = Math.floor(kingdom.gold / 2);
      kingdom.prestige = clampNonneg(kingdom.prestige - 3);
    }
  }
  if (kingdom.gold < 0) {
    kingdom.gold = 0;
  }
}

function tick(kingdom, count) {
  for (let i = 0; i < count; i += 1) {
    advanceOne(kingdom);
  }
}

module.exports = {
  canPay,
  pay,
  build,
  upgradeCost,
  upgrade,
  demolish,
  advanceOne,
  tick,
};
