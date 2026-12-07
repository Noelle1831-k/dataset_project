"use strict";

function summarize(store) {
  const active = store.size();
  let total = 0;
  let biggest = 0;
  let fixed = 0;
  let prioSum = 0;
  for (const tid of store.order) {
    const task = store.get(tid);
    if (task === null) {
      continue;
    }
    total += task.dur;
    if (task.dur > biggest) {
      biggest = task.dur;
    }
    if (task.fixed === 1) {
      fixed += 1;
    }
    prioSum += task.prio;
  }
  let mean = 0;
  if (active > 0) {
    mean = Math.floor(total / active);
  }
  return { active: active, total: total, mean: mean, max: biggest, fixed: fixed, prioSum: prioSum };
}

function statsLine(store) {
  const data = summarize(store);
  return "STATS " + data.active + " " + data.total + " " + data.mean + " " +
    data.max + " " + data.fixed + " " + data.prioSum;
}

function histLine(store, hist) {
  return "HIST " + hist.depth() + " " + store.applied;
}

function loadRatio(store) {
  const data = summarize(store);
  const lines = [statsLine(store)];
  let used = 0;
  if (store.work > 0) {
    used = Math.floor((data.total * 10000) / store.work);
  }
  lines.push("LOAD " + used);
  return lines;
}

function renderStats(store, mode) {
  if (mode === "LOAD") {
    return loadRatio(store);
  }
  return [statsLine(store)];
}

module.exports = { summarize, statsLine, histLine, loadRatio, renderStats };
