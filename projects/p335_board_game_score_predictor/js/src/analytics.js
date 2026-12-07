"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const storeApi = require("./store");

function skillValues(store) {
  const values = [];
  for (const player of store.players) {
    values.push(player.skill);
  }
  values.sort(function (left, right) {
    return left - right;
  });
  return values;
}

function averageSkill(store) {
  const count = storeApi.playerCount(store);
  if (count === 0) {
    return 0;
  }
  let total = 0;
  for (const player of store.players) {
    total += player.skill;
  }
  return Math.floor(total / count);
}

function medianSkill(store) {
  const values = skillValues(store);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function averageActual(store) {
  const games = storeApi.totalGames(store);
  if (games === 0) {
    return 0;
  }
  return Math.floor(storeApi.totalActual(store) / games);
}

function outlierPlayer(store) {
  let bestPid = 0;
  let bestGap = -1;
  for (const player of store.players) {
    const gap = Math.abs(ranking.biasOf(player));
    if (gap > bestGap) {
      bestGap = gap;
      bestPid = player.pid;
    } else if (gap === bestGap && player.pid < bestPid) {
      bestPid = player.pid;
    }
  }
  return bestPid;
}

function predictedTotal(store, gtype) {
  let total = 0;
  const count = storeApi.playerCount(store);
  for (const player of store.players) {
    total += ranking.predictScore(player, gtype, count);
  }
  return total;
}

function normalizedAverage(store) {
  const count = storeApi.playerCount(store);
  if (count === 0) {
    return 0;
  }
  return parser.truncDiv(predictedTotal(store, "ARENA"), count);
}

function statsLine(store) {
  return [
    "STATS",
    "players=" + String(storeApi.playerCount(store)),
    "games=" + String(storeApi.totalGames(store)),
    "avg_skill=" + String(averageSkill(store)),
    "median_skill=" + String(medianSkill(store)),
    "avg_actual=" + String(averageActual(store)),
    "best=" + String(ranking.bestPlayer(store, "ARENA")),
    "outlier=" + String(outlierPlayer(store)),
  ].join(" ");
}

module.exports = {
  skillValues,
  averageSkill,
  medianSkill,
  averageActual,
  outlierPlayer,
  predictedTotal,
  normalizedAverage,
  statsLine,
};
