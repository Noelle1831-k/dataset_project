"use strict";

const store = require("./store");

function totalBuildings(kingdom) {
  let total = 0;
  for (const count of kingdom.buildings) {
    total += count;
  }
  return total;
}

function unitCapacity(kingdom) {
  return 50 + kingdom.buildings[1] * 20;
}

function canAfford(kingdom, costs, count) {
  if (kingdom.gold < costs[0] * count) {
    return false;
  }
  if (kingdom.food < costs[1] * count) {
    return false;
  }
  if (kingdom.wood < costs[2] * count) {
    return false;
  }
  if (kingdom.stone < costs[3] * count) {
    return false;
  }
  return true;
}

function pay(kingdom, costs, count) {
  kingdom.gold -= costs[0] * count;
  kingdom.food -= costs[1] * count;
  kingdom.wood -= costs[2] * count;
  kingdom.stone -= costs[3] * count;
}

function findTarget(app, kid) {
  if (kid === "p" || !kid.startsWith("k")) {
    return null;
  }
  const target = store.kingdomById(app, kid);
  if (target === null || target.vassal) {
    return null;
  }
  return target;
}

function capturable(app) {
  const result = [];
  for (const kingdom of app.kingdoms) {
    if (kingdom.kid !== "p" && !kingdom.vassal) {
      result.push(kingdom.kid);
    }
  }
  return result;
}

function unitHeadcount(kingdom, unitIndex) {
  if (unitIndex < 0 || unitIndex >= kingdom.army.length) {
    return 0;
  }
  return kingdom.army[unitIndex];
}

module.exports = {
  totalBuildings,
  unitCapacity,
  canAfford,
  pay,
  findTarget,
  capturable,
  unitHeadcount,
};
