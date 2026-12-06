"use strict";

const { ARMY_LIMIT } = require("./store");

function medianIncome(incomes) {
  if (incomes.length === 0) {
    return 0;
  }
  const ordered = incomes.slice();
  ordered.sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function collectIncomes(state) {
  const values = [];
  for (let index = 0; index < state.structures.length; index += 1) {
    values.push(state.structures[index].income);
  }
  return values;
}

function summarize(state) {
  const structures = state.structures;
  const count = structures.length;
  let totalIncome = 0;
  let totalCost = 0;
  let maxIncome = 0;
  let minIncome = 0;
  for (let index = 0; index < count; index += 1) {
    const structure = structures[index];
    totalIncome += structure.income;
    totalCost += structure.totalCost();
    if (index === 0) {
      minIncome = structure.income;
    }
    if (maxIncome < structure.income) {
      maxIncome = structure.income;
    }
    if (minIncome > structure.income) {
      minIncome = structure.income;
    }
  }
  const mean = count > 0 ? Math.floor(totalIncome / count) : 0;
  const median = medianIncome(collectIncomes(state));
  let outliers = 0;
  for (let index = 0; index < count; index += 1) {
    if (structures[index].income > mean * 2) {
      outliers += 1;
    }
  }
  let upkeep = Math.floor(state.army / 2);
  if (upkeep > ARMY_LIMIT) {
    upkeep = ARMY_LIMIT;
  }
  return "STATS " + count + " " + totalIncome + " " + mean + " " + median +
    " " + maxIncome + " " + minIncome + " " + totalCost + " " + state.army +
    " " + upkeep + " " + state.wins + " " + state.turn + " " + outliers;
}

module.exports = { medianIncome, collectIncomes, summarize };
