"use strict";

const { provinceScore } = require("./store");

function collectStats(state) {
  let owned = 0;
  let enemy = 0;
  let troops = 0;
  let forts = 0;
  let scoreSum = 0;
  for (const province of state.provinces) {
    if (province.owner === "P") {
      owned += 1;
    } else {
      enemy += 1;
    }
    troops += province.garrison;
    forts += province.fort;
    scoreSum += provinceScore(province);
  }
  const average = state.n > 0 ? Math.floor(scoreSum / state.n) : 0;
  return { owned, enemy, troops, forts, average };
}

function statsCommand(state) {
  if (state.n === 0) {
    return "ERR STATE";
  }
  const summary = collectStats(state);
  return [
    "STATS",
    state.turns,
    state.gold,
    state.manpower,
    summary.owned,
    summary.enemy,
    summary.troops,
    summary.forts,
    summary.average,
  ].join(" ");
}

module.exports = { collectStats, statsCommand };
