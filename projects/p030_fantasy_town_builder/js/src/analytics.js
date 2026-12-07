"use strict";

const ranking = require("./ranking");
const store = require("./store");

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function happinessValue(town) {
  let bonus = 0;
  for (const item of town.buildings) {
    bonus += store.typeInfo(item.type).happy * item.level;
  }
  const room = store.capacity(town);
  let penalty = 0;
  if (town.population > room) {
    penalty = Math.floor((town.population - room) / 2);
  }
  return clamp(50 + bonus - penalty, 0, 100);
}

function townStats(town) {
  let totalScore = 0;
  let totalLevel = 0;
  for (const item of town.buildings) {
    totalScore += ranking.scoreOf(town, item);
    totalLevel += item.level;
  }
  const count = town.buildings.length;
  const average = count > 0 ? Math.floor(totalLevel / count) : 0;
  let quests = 0;
  if (count >= 3) {
    quests += 1;
  }
  if (town.population >= 20) {
    quests += 1;
  }
  if (town.happiness >= 70) {
    quests += 1;
  }
  if (town.turn >= 10) {
    quests += 1;
  }
  if (town.gold >= 200) {
    quests += 1;
  }
  return {
    gold: town.gold, wood: town.wood, mana: town.mana, turn: town.turn,
    maxTurn: town.maxTurn, population: town.population,
    happiness: town.happiness, peakPop: town.peakPop, buildings: count,
    averageLevel: average, totalScore,
    topScore: ranking.bestScore(town), quests,
  };
}

module.exports = { clamp, happinessValue, townStats };
