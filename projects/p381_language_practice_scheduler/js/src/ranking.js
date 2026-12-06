"use strict";

function score(session) {
  if (session.minutes <= 0) {
    return 0;
  }
  return Math.floor((session.logged * 10000) / session.minutes);
}

function compareByScore(a, b) {
  const left = score(a);
  const right = score(b);
  if (left !== right) {
    return right - left;
  }
  if (a.minutes !== b.minutes) {
    return b.minutes - a.minutes;
  }
  if (a.sid < b.sid) {
    return -1;
  }
  return a.sid > b.sid ? 1 : 0;
}

function orderByScore(sessions) {
  return sessions.slice().sort(compareByScore);
}

function runRank(store, topK) {
  const ranked = orderByScore(store.ordered());
  const shown = ranked.slice(0, topK);
  const lines = ["RANK " + shown.length];
  let position = 0;
  for (const session of shown) {
    position += 1;
    lines.push("R " + position + " " + session.sid + " " + score(session));
  }
  return lines;
}

function compareByPlan(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.minutes !== b.minutes) {
    return a.minutes - b.minutes;
  }
  if (a.sid < b.sid) {
    return -1;
  }
  return a.sid > b.sid ? 1 : 0;
}

function runPlan(store, budget) {
  const ordered = store.ordered().sort(compareByPlan);
  let used = 0;
  const picks = [];
  for (const session of ordered) {
    if (session.minutes > budget - used) {
      continue;
    }
    used += session.minutes;
    picks.push(session);
  }
  const lines = ["PLAN " + used + " " + picks.length];
  for (const session of picks) {
    lines.push("PICK " + session.sid + " " + session.minutes);
  }
  return lines;
}

module.exports = { score, compareByScore, orderByScore, runRank, compareByPlan, runPlan };
