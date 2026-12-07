"use strict";

const history = require("./history");
const store = require("./store");

function build(kingdom, kind, count) {
  const cost = store.BUILD_COST[kind];
  const totalGold = cost[0] * count;
  const totalWood = cost[1] * count;
  if (kingdom.gold < totalGold || kingdom.wood < totalWood) {
    return ["ERR RES"];
  }
  history.push(kingdom);
  kingdom.gold -= totalGold;
  kingdom.wood -= totalWood;
  kingdom.buildings[kind] += count;
  return [
    "OK BUILD type=" + kind + " count=" + kingdom.buildings[kind] +
    " gold=" + kingdom.gold + " wood=" + kingdom.wood,
  ];
}

function train(kingdom, unit, count) {
  const cost = store.UNIT_COST[unit];
  const totalGold = cost[0] * count;
  const totalFood = cost[1] * count;
  if (kingdom.gold < totalGold || kingdom.food < totalFood) {
    return ["ERR RES"];
  }
  if (kingdom.armyTotal() + count > kingdom.armyCap()) {
    return ["ERR CAP"];
  }
  history.push(kingdom);
  kingdom.gold -= totalGold;
  kingdom.food -= totalFood;
  kingdom.army[unit] += count;
  return [
    "OK TRAIN unit=" + unit + " count=" + kingdom.army[unit] +
    " gold=" + kingdom.gold + " food=" + kingdom.food,
  ];
}

function removeUnits(kingdom, casualties) {
  let remaining = casualties;
  let removed = 0;
  for (const unit of store.UNIT_TYPES) {
    if (remaining <= 0) {
      break;
    }
    const available = kingdom.army[unit];
    const take = available < remaining ? available : remaining;
    kingdom.army[unit] -= take;
    remaining -= take;
    removed += take;
  }
  return removed;
}

function tick(kingdom, ticks) {
  history.push(kingdom);
  let step = 0;
  while (step < ticks) {
    kingdom.tick += 1;
    kingdom.gold += 4 * kingdom.buildings.mine + 1;
    kingdom.wood += 3 + kingdom.buildings.mine;
    kingdom.food += 6 * kingdom.buildings.farm;
    const upkeep = Math.floor((kingdom.armyTotal() + 3) / 4);
    kingdom.food -= upkeep;
    if (kingdom.food < 0) {
      kingdom.food = 0;
      const lose = Math.floor((kingdom.armyTotal() + 9) / 10);
      removeUnits(kingdom, lose);
    }
    step += 1;
  }
  return [
    "OK TICK ticks=" + ticks + " gold=" + kingdom.gold + " food=" + kingdom.food +
    " wood=" + kingdom.wood + " army=" + kingdom.armyTotal(),
  ];
}

function raid(kingdom, targetId) {
  const target = kingdom.findTarget(targetId);
  if (target === null) {
    return ["ERR ID"];
  }
  if (target.conquered) {
    return ["ERR CONQUERED"];
  }
  if (kingdom.armyTotal() === 0) {
    return ["ERR ARMY"];
  }
  const power = kingdom.combatPower();
  const defense = target.defense;
  history.push(kingdom);
  let casualties = 0;
  let result = "loss";
  if (power >= defense) {
    casualties = Math.floor(defense / 5);
    kingdom.gold += target.loot;
    kingdom.food += target.food;
    target.conquered = true;
    result = "win";
  } else {
    casualties = Math.floor((defense - power) / 3) + 1;
  }
  const removed = removeUnits(kingdom, casualties);
  return [
    "OK RAID target=" + targetId + " result=" + result + " casualties=" + removed +
    " gold=" + kingdom.gold + " food=" + kingdom.food,
  ];
}

module.exports = { build, train, removeUnits, tick, raid };
