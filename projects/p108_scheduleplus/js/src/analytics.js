"use strict";

const MAX_TIME = 1440;

function summarize(store) {
  const tasks = store.allTasks();
  const n = tasks.length;
  let minutes = 0;
  let hi = 0;
  let lo = 0;
  for (const task of tasks) {
    minutes += task.duration;
    if (task.priority === 5) {
      hi += 1;
    }
    if (task.priority <= 2) {
      lo += 1;
    }
  }
  let mean = 0;
  if (n > 0) {
    mean = Math.floor(minutes / n);
  }
  const util = Math.floor((minutes * 10000) / MAX_TIME);
  return { n: n, minutes: minutes, mean: mean, util: util, hi: hi, lo: lo };
}

function statsLine(store) {
  const s = summarize(store);
  const text =
    "STATS n=" + s.n + " minutes=" + s.minutes + " mean=" + s.mean +
    " util=" + s.util + " hi=" + s.hi + " lo=" + s.lo;
  return [text];
}

module.exports = { summarize, statsLine };
