"use strict";

const { scoreOf } = require("./ranking");
const { statusOf } = require("./store");

function medianValue(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) {
    return 0;
  }
  return ordered[Math.floor(ordered.length / 2)];
}

function bestTask(store) {
  let best = null;
  for (const task of store.sortedTasks()) {
    if (best === null) {
      best = task;
      continue;
    }
    if (scoreOf(task) > scoreOf(best)) {
      best = task;
    }
  }
  return best;
}

function statsLines(store) {
  const total = store.size();
  let openCount = 0;
  let doneCount = 0;
  let durationSum = 0;
  const durations = [];
  let index = 0;
  while (index < total) {
    const task = store.tasks[index];
    durations.push(task.dur);
    durationSum += task.dur;
    if (statusOf(task) === "done") {
      doneCount += 1;
    } else {
      openCount += 1;
    }
    index += 1;
  }
  const average = total > 0 ? Math.floor(durationSum / total) : 0;
  const top = bestTask(store);
  return [
    "total " + total,
    "open " + openCount,
    "done " + doneCount,
    "dur " + durationSum,
    "avg " + average,
    "median " + medianValue(durations),
    "top " + (top === null ? "-" : top.id),
  ];
}

module.exports = { medianValue, bestTask, statsLines };
