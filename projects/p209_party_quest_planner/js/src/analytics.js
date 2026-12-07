"use strict";

const ranking = require("./ranking");
const store = require("./store");

function countAssigned(state) {
  let assigned = 0;
  for (const member of state.members.values()) {
    if (member.quest !== 0) {
      assigned += 1;
    }
  }
  return assigned;
}

function countStatus(state, status) {
  let total = 0;
  for (const quest of state.quests.values()) {
    if (quest.status === status) {
      total += 1;
    }
  }
  return total;
}

function cmdStats(state, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const memberCount = state.members.size;
  const assigned = countAssigned(state);
  const questCount = state.quests.size;
  const openCount = countStatus(state, store.OPEN);
  const doneCount = countStatus(state, store.DONE);
  const overdueCount = countStatus(state, store.OVERDUE);
  let workTotal = 0;
  for (const quest of state.quests.values()) {
    workTotal += quest.work;
  }
  let scoreTotal = 0;
  for (const quest of state.quests.values()) {
    if (quest.status === store.OPEN) {
      scoreTotal += ranking.scoreQuest(state, quest).score;
    }
  }
  let avgScore = 0;
  if (openCount > 0) {
    avgScore = Math.floor(scoreTotal / openCount);
  }
  let powerTotal = 0;
  for (const member of state.members.values()) {
    powerTotal += member.power;
  }
  let avgPower = 0;
  if (memberCount > 0) {
    avgPower = Math.floor(powerTotal / memberCount);
  }
  return [
    `STATS MEMBERS ${memberCount} ASSIGNED ${assigned} QUESTS ${questCount} ` +
      `OPEN ${openCount} DONE ${doneCount} OVERDUE ${overdueCount} ` +
      `WORK ${workTotal} ALERTS ${state.alerts} AVGSCORE ${avgScore} AVGPOW ${avgPower}`
  ];
}

module.exports = {
  cmdStats
};
