"use strict";

const parser = require("./parser");

function stats(store, tokens) {
  if (tokens.length !== 1) {
    console.log("ERR SYNTAX");
    return;
  }
  const count = store.items.length;
  if (count === 0) {
    console.log("OK STATS 0 0 0 0 0 0 0 0");
    return;
  }
  let totalPower = 0;
  let totalLoyalty = 0;
  let totalScore = 0;
  const values = [];
  for (const item of store.items) {
    totalPower += item.power;
    totalLoyalty += item.loyalty;
    totalScore += parser.territoryScore(item.power, item.loyalty, item.terrain);
    values.push(item.power);
  }
  values.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  let median = 0;
  if (count % 2 === 1) {
    median = values[middle];
  } else {
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  const highest = values[count - 1];
  const lowest = values[0];
  const averagePower = Math.floor(totalPower / count);
  const averageLoyalty = Math.floor(totalLoyalty / count);
  console.log("OK STATS", count, totalPower, averagePower, median,
    highest, lowest, averageLoyalty, totalScore);
}

module.exports = { stats };
