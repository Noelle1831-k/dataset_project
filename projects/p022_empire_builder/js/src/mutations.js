"use strict";

const store = require("./store");

function attackPower(emp) {
  let power = 0;
  for (const key of store.UNIT_ORDER) {
    power += store.UNIT_ATTACK[key] * emp.units[key];
  }
  return power;
}

function defenseValue(emp) {
  let defense = 0;
  for (const key of store.BUILDING_ORDER) {
    defense += store.BUILDING_DEFENSE[key] * emp.buildings[key];
  }
  return defense;
}

function upkeepValue(emp) {
  let upkeep = 0;
  for (const key of store.UNIT_ORDER) {
    upkeep += store.UNIT_UPKEEP[key] * emp.units[key];
  }
  return upkeep;
}

function removeUnits(emp, losses) {
  let removed = 0;
  for (const key of store.UNIT_ORDER) {
    if (removed >= losses) {
      break;
    }
    let take = losses - removed;
    if (emp.units[key] < take) {
      take = emp.units[key];
    }
    emp.units[key] -= take;
    removed += take;
  }
  return removed;
}

function affordableBuild(emp, btype, count) {
  const cost = store.BUILDING_COST[btype];
  return emp.gold >= cost[0] * count && emp.wood >= cost[1] * count;
}

function affordableTrain(emp, utype, count) {
  const cost = store.UNIT_COST[utype];
  return emp.gold >= cost[0] * count && emp.food >= cost[1] * count;
}

function applyBuild(emp, btype, count) {
  const cost = store.BUILDING_COST[btype];
  emp.gold -= cost[0] * count;
  emp.wood -= cost[1] * count;
  emp.buildings[btype] += count;
  return `BUILD ${btype} ${count} total=${emp.buildings[btype]} gold=${emp.gold} wood=${emp.wood}`;
}

function applyTrain(emp, utype, count) {
  const cost = store.UNIT_COST[utype];
  emp.gold -= cost[0] * count;
  emp.food -= cost[1] * count;
  emp.units[utype] += count;
  return `TRAIN ${utype} ${count} total=${emp.units[utype]} gold=${emp.gold} food=${emp.food}`;
}

function applyRaid(emp, target, garrison) {
  const power = attackPower(emp);
  emp.raids += 1;
  let lootGold = 0;
  let lootWood = 0;
  let losses = 0;
  let result = "LOSS";
  if (power > garrison) {
    result = "WIN";
    lootGold = garrison * 4;
    lootWood = garrison * 2;
    losses = Math.floor(garrison / 4);
    emp.wins += 1;
  } else if (power === garrison) {
    result = "DRAW";
    losses = 1;
  } else {
    losses = Math.floor(garrison / 2) + 1;
  }
  const lost = removeUnits(emp, losses);
  emp.gold += lootGold;
  emp.wood += lootWood;
  return `RAID ${target} ${result} loot=${lootGold} loot=${lootWood} lost=${lost}`;
}

function applyTick(emp, ticks) {
  let deserters = 0;
  for (let t = 0; t < ticks; t += 1) {
    emp.turn += 1;
    for (const key of store.BUILDING_ORDER) {
      const yields = store.BUILDING_YIELD[key];
      const owned = emp.buildings[key];
      emp.gold += yields[0] * owned;
      emp.food += yields[1] * owned;
      emp.wood += yields[2] * owned;
    }
    emp.food -= upkeepValue(emp);
    if (emp.food < 0) {
      emp.food = 0;
      const gone = removeUnits(emp, 1);
      if (gone > 0) {
        deserters += 1;
        emp.deserters += 1;
      }
    }
  }
  return `TICK ${ticks} turn=${emp.turn} gold=${emp.gold} food=${emp.food} wood=${emp.wood} deserters=${deserters}`;
}

module.exports = {
  attackPower,
  defenseValue,
  upkeepValue,
  removeUnits,
  affordableBuild,
  affordableTrain,
  applyBuild,
  applyTrain,
  applyRaid,
  applyTick,
};
