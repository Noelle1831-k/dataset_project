"use strict";

const parser = require("./parser");

function categoryTotals(tasks) {
  const counts = {};
  const minutes = {};
  for (let i = 0; i < parser.CATEGORIES.length; i += 1) {
    const name = parser.CATEGORIES[i];
    counts[name] = 0;
    minutes[name] = 0;
  }
  for (let i = 0; i < tasks.length; i += 1) {
    const task = tasks[i];
    counts[task.category] += 1;
    minutes[task.category] += task.duration;
  }
  return { counts, minutes };
}

function meanPriority(sumPriority, total) {
  if (total <= 0) {
    return 0;
  }
  return Math.floor((sumPriority * 100) / total);
}

function utilisation(used) {
  return Math.floor((used * 10000) / parser.DAY_MINUTES);
}

function statsLines(store) {
  const tasks = store.ordered();
  const total = tasks.length;
  let used = 0;
  let sumPriority = 0;
  let scheduled = 0;
  for (let i = 0; i < tasks.length; i += 1) {
    sumPriority += tasks[i].priority;
    if (tasks[i].start >= 0) {
      scheduled += 1;
      used += tasks[i].duration;
    }
  }
  const totals = categoryTotals(tasks);
  const lines = [
    "STATS " + total,
    "SCHED " + scheduled,
    "USED " + used,
    "IDLE " + (parser.DAY_MINUTES - used),
    "PRIO " + sumPriority + " " + meanPriority(sumPriority, total),
    "UTIL " + utilisation(used),
  ];
  for (let i = 0; i < parser.CATEGORIES.length; i += 1) {
    const name = parser.CATEGORIES[i];
    if (totals.counts[name] > 0) {
      lines.push("CAT " + name + " " + totals.counts[name] + " " + totals.minutes[name]);
    }
  }
  return lines;
}

function renderStats(store) {
  return statsLines(store);
}

module.exports = { categoryTotals, meanPriority, utilisation, statsLines, renderStats };
