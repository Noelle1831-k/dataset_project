"use strict";

const store = require("./store");

function computeRates(state) {
  const config = store.planetConfig(state.planet);
  const rates = { metal: 0, energy: 0, food: 0, science: 0,
                  energyCost: 0, foodCost: 0 };
  for (const item of state.structures) {
    const level = item.level;
    if (item.type === 1) {
      rates.metal += (3 + config.mineBonus) * level;
      rates.energyCost += level;
    } else if (item.type === 2) {
      rates.energy += (4 + config.solarBonus) * level;
    } else if (item.type === 3) {
      rates.food += (3 + config.farmBonus) * level;
      rates.energyCost += level;
    } else if (item.type === 4) {
      rates.science += 2 * level;
      rates.energyCost += 2 * level;
      rates.foodCost += level;
    }
  }
  return rates;
}

function computeStats(state) {
  const count = state.structures.length;
  const levels = state.structures.map((item) => item.level).sort((a, b) => a - b);
  const totalLevel = levels.reduce((total, value) => total + value, 0);
  const capacity = store.totalCapacity(state);
  const mean = count === 0 ? 0 : Math.floor(totalLevel / count);
  const median = count === 0 ? 0 : levels[Math.floor((count - 1) / 2)];
  const counts = [0, 0, 0, 0, 0];
  for (const item of state.structures) {
    counts[item.type] += 1;
  }
  let bestType = -1;
  let bestCount = 0;
  for (const typeId of store.TYPE_ORDER) {
    if (counts[typeId] > bestCount) {
      bestCount = counts[typeId];
      bestType = typeId;
    }
  }
  const dominant = bestType < 0 ? "NONE" : store.typeName(bestType);
  const weights = [50, 40, 30, 20, 10];
  let score = 0;
  for (const item of state.structures) {
    score += item.level * 1000 + weights[item.type];
  }
  return { count, levels: totalLevel, capacity, mean, median, dominant, score };
}

module.exports = { computeRates, computeStats };
