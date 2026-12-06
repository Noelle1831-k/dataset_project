"use strict";

const store = require("./store");

function collectStats(world, owner) {
  const troops = [];
  let totalGold = 0;
  for (let i = 0; i < world.provinces.length; i += 1) {
    const province = world.provinces[i];
    if (owner !== undefined && province.owner !== owner) {
      continue;
    }
    troops.push(province.troops);
    totalGold += province.gold;
  }
  const count = troops.length;
  let totalTroops = 0;
  for (let i = 0; i < troops.length; i += 1) {
    totalTroops += troops[i];
  }
  let mean = 0;
  let median = 0;
  let maximum = 0;
  if (count > 0) {
    mean = Math.floor(totalTroops / count);
    troops.sort((left, right) => left - right);
    if (count % 2 === 1) {
      median = troops[Math.floor(count / 2)];
    } else {
      median = Math.floor((troops[count / 2 - 1] + troops[count / 2]) / 2);
    }
    maximum = troops[count - 1];
  }
  return {
    count: count,
    troops: totalTroops,
    gold: totalGold,
    mean: mean,
    median: median,
    max: maximum,
  };
}

function statsLine(world, owner) {
  const numbers = collectStats(world, owner);
  return `STATS count=${numbers.count} troops=${numbers.troops} ` +
    `gold=${numbers.gold} mean=${numbers.mean} median=${numbers.median} ` +
    `max=${numbers.max}`;
}

function powerTotal(world, owner) {
  let total = 0;
  for (let i = 0; i < world.provinces.length; i += 1) {
    const province = world.provinces[i];
    if (owner !== undefined && province.owner !== owner) {
      continue;
    }
    total += province.troops * 10 + store.scoreBonus(province.terrain);
  }
  return total;
}

module.exports = { collectStats, statsLine, powerTotal };
