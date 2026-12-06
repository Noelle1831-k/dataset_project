"use strict";

const { readyCount } = require("./mutations");
const { activeCount, sortedUsers } = require("./query");

const SKILL_COUNT = 3;

function meanOf(values, count) {
  if (count === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / count);
}

function statTotals(store) {
  let minutes = 0;
  let xp = 0;
  for (const user of store.users) {
    minutes += user.minutes;
    xp += user.xp;
  }
  return { minutes: minutes, xp: xp };
}

function leaderOf(store) {
  let bestId = "-";
  let bestTotal = 0;
  for (const user of sortedUsers(store)) {
    const total = user.totalScore();
    if (total > bestTotal) {
      bestTotal = total;
      bestId = user.uid;
    }
  }
  return { id: bestId, total: bestTotal };
}

function goalTotals(store) {
  let achieved = 0;
  let defined = 0;
  for (const user of store.users) {
    achieved += readyCount(user);
    for (let skill = 0; skill < SKILL_COUNT; skill += 1) {
      if (user.goals[skill] > 0) {
        defined += 1;
      }
    }
  }
  return { achieved: achieved, defined: defined };
}

function statsReport(store, historyDepth) {
  const lines = [];
  const count = store.count();
  lines.push("USERS " + String(count));
  const totals = statTotals(store);
  lines.push("MINUTES " + String(totals.minutes));
  lines.push("XP " + String(totals.xp));
  const leader = leaderOf(store);
  lines.push("LEADER " + leader.id + " " + String(leader.total));
  const averages = [];
  for (let skill = 0; skill < SKILL_COUNT; skill += 1) {
    const values = store.users.map((user) => user.scores[skill]);
    averages.push(String(meanOf(values, count)));
  }
  lines.push("AVG " + averages.join(" "));
  const goals = goalTotals(store);
  lines.push("GOALS " + String(goals.achieved) + " " + String(goals.defined));
  const active = [];
  for (let skill = 0; skill < SKILL_COUNT; skill += 1) {
    active.push(String(activeCount(store, skill)));
  }
  lines.push("ACTIVE " + active.join(" "));
  lines.push("HISTORY " + String(historyDepth));
  return lines;
}

module.exports = { meanOf, statTotals, leaderOf, goalTotals, statsReport };
