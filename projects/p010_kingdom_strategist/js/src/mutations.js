"use strict";

const store = require("./store");
const history = require("./history");
const query = require("./query");

const TERRAIN_MOD = [
  [10000, 11000, 10500],
  [10000, 10500, 11500],
  [10000, 8000, 7000],
  [10000, 7000, 6000],
];

function doBuild(app, building, count) {
  const player = app.kingdoms[0];
  if (query.totalBuildings(player) + count > 150) {
    return "LIMIT";
  }
  const costs = store.BUILD_COST[building];
  if (!query.canAfford(player, costs, count)) {
    return "RESOURCES";
  }
  history.snapshot(app);
  query.pay(player, costs, count);
  player.buildings[building] += count;
  return null;
}

function doTrain(app, unit, count) {
  const player = app.kingdoms[0];
  if (store.armyTotal(player) + count > query.unitCapacity(player)) {
    return "CAPACITY";
  }
  const costs = store.UNIT_COST[unit];
  if (!query.canAfford(player, costs, count)) {
    return "RESOURCES";
  }
  history.snapshot(app);
  query.pay(player, costs, count);
  player.army[unit] += count;
  return null;
}

function doTurn(app, ticks) {
  history.snapshot(app);
  const player = app.kingdoms[0];
  for (let step = 0; step < ticks; step += 1) {
    player.gold += 3 + player.buildings[2] * 8;
    player.food += 5 + player.buildings[0] * 6;
    player.wood += 2 + player.lands * 3;
    player.stone += 1 + player.buildings[3] * 4;
    const upkeep = Math.floor((store.armyTotal(player) + 9) / 10);
    if (player.food >= upkeep) {
      player.food -= upkeep;
    } else {
      player.food = 0;
      for (let index = 0; index < 4; index += 1) {
        player.army[index] -= Math.floor(player.army[index] / 20);
      }
    }
    for (let index = 1; index < 6; index += 1) {
      const rival = app.kingdoms[index];
      if (!rival.vassal) {
        rival.gold += 2 + index;
        rival.army[0] += 1;
      }
    }
    app.tick += 1;
  }
  return null;
}

function battlePowers(player, target, unit, count) {
  const mod = TERRAIN_MOD[unit][target.terrain];
  const attacker = Math.floor((count * store.UNIT_ATK[unit] * mod) / 10000);
  const defenderPoints = store.armyPoints(target);
  const defender = Math.floor((defenderPoints * (10000 + target.buildings[4] * 400)) / 10000);
  return [attacker, defender];
}

function doMarch(app, kid, unit, count) {
  const player = app.kingdoms[0];
  const target = query.findTarget(app, kid);
  if (target === null) {
    return "TARGET";
  }
  if (count > query.unitHeadcount(player, unit)) {
    return "TROOPS";
  }
  const [attacker, defender] = battlePowers(player, target, unit, count);
  const den = attacker + defender;
  if (den <= 0) {
    return "TARGET";
  }
  history.snapshot(app);
  const lost = Math.floor((count * defender) / den);
  let defenderLost = 0;
  for (let index = 0; index < 4; index += 1) {
    const cut = Math.floor((target.army[index] * attacker) / den);
    target.army[index] -= cut;
    defenderLost += cut;
  }
  player.army[unit] -= lost;
  if (attacker >= defender) {
    player.lands += target.lands;
    target.lands = 0;
    target.vassal = true;
    target.army = [0, 0, 0, 0];
    const lootGold = Math.floor(target.gold / 2);
    player.gold += lootGold;
    target.gold -= lootGold;
    const lootFood = Math.floor(target.food / 2);
    player.food += lootFood;
    target.food -= lootFood;
    const lootWood = Math.floor(target.wood / 2);
    player.wood += lootWood;
    target.wood -= lootWood;
    const lootStone = Math.floor(target.stone / 2);
    player.stone += lootStone;
    target.stone -= lootStone;
    return { result: "WIN", lost, defenderLost, lands: player.lands };
  }
  return { result: "LOSE", lost, defenderLost, lands: player.lands };
}

module.exports = { TERRAIN_MOD, doBuild, doTrain, doTurn, battlePowers, doMarch };
