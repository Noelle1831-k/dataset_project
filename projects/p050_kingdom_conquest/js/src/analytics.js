"use strict";

function freeDefenses(kingdom) {
  const values = [];
  for (const target of kingdom.targets) {
    if (!target.conquered) {
      values.push(target.defense);
    }
  }
  return values;
}

function meanDefense(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianDefense(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) / 2);
  return ordered[index];
}

function stats(kingdom) {
  const values = freeDefenses(kingdom);
  return [
    "STATS tick=" + kingdom.tick +
    " buildings=" + kingdom.buildingTotal() +
    " army=" + kingdom.armyTotal() +
    " power=" + kingdom.combatPower() +
    " defense=" + kingdom.wallDefense() +
    " gold=" + kingdom.gold +
    " food=" + kingdom.food +
    " wood=" + kingdom.wood +
    " conquered=" + kingdom.conqueredTotal() +
    " mean_def=" + meanDefense(values) +
    " median_def=" + medianDefense(values),
  ];
}

module.exports = { freeDefenses, meanDefense, medianDefense, stats };
