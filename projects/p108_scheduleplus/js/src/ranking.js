"use strict";

const storeLib = require("./store");

function scoreOf(task) {
  return task.priority * 1000 + (1440 - task.start);
}

function rankTopk(store, k) {
  const rows = store.allTasks().slice();
  rows.sort((a, b) => {
    const scoreDiff = scoreOf(b) - scoreOf(a);
    if (scoreDiff !== 0) {
      return scoreDiff;
    }
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  return rows.slice(0, k);
}

function planWindow(store, start, end) {
  const picks = [];
  for (const task of store.allTasks()) {
    if (task.start >= start && storeLib.endOf(task) <= end) {
      picks.push(task);
    }
  }
  picks.sort((a, b) => {
    const ea = storeLib.endOf(a);
    const eb = storeLib.endOf(b);
    if (ea !== eb) {
      return ea - eb;
    }
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  const n = picks.length;
  const best = [];
  const take = [];
  const prev = [];
  for (let i = 0; i <= n; i += 1) {
    best.push([0, 0]);
    take.push(false);
  }
  let i = 0;
  while (i < n) {
    let p = i - 1;
    while (p >= 0) {
      if (storeLib.endOf(picks[p]) <= picks[i].start) {
        break;
      }
      p -= 1;
    }
    prev.push(p);
    const skip = best[i];
    const cand = [
      best[p + 1][0] + picks[i].priority,
      best[p + 1][1] + picks[i].duration,
    ];
    if (cand[0] > skip[0] || (cand[0] === skip[0] && cand[1] < skip[1])) {
      best[i + 1] = cand;
      take[i + 1] = true;
    } else {
      best[i + 1] = skip;
    }
    i += 1;
  }
  const chosen = [];
  let at = n;
  while (at > 0) {
    if (take[at]) {
      chosen.push(picks[at - 1]);
      at = prev[at - 1] + 1;
    } else {
      at -= 1;
    }
  }
  chosen.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  return { total: best[n][0], chosen: chosen };
}

module.exports = { scoreOf, rankTopk, planWindow };
