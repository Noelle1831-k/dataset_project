"use strict";

const DAY_COUNT = 7;

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  if (size % 2 === 1) {
    return ordered[Math.floor(size / 2)];
  }
  return Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
}

function busiestDay(store) {
  let bestDay = -1;
  let bestValue = -1;
  let day = 0;
  while (day < DAY_COUNT) {
    const tasks = store.dayTasks(day);
    if (tasks.length > 0) {
      let openDur = 0;
      for (const task of tasks) {
        if (task.status === "OPEN") {
          openDur += task.dur;
        }
      }
      if (openDur > bestValue) {
        bestValue = openDur;
        bestDay = day;
      }
    }
    day += 1;
  }
  return bestDay;
}

function stats(store) {
  const count = store.size();
  let done = 0;
  let totalDur = 0;
  let openDur = 0;
  const durs = [];
  const days = new Array(DAY_COUNT).fill(0);
  for (const task of store.allTasks()) {
    totalDur += task.dur;
    durs.push(task.dur);
    days[task.day] += 1;
    if (task.status === "DONE") {
      done += 1;
    } else {
      openDur += task.dur;
    }
  }
  let usedDays = 0;
  for (const value of days) {
    if (value > 0) {
      usedDays += 1;
    }
  }
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(totalDur / count);
  }
  return [
    "S count " + String(count),
    "S done " + String(done),
    "S open " + String(count - done),
    "S totalDur " + String(totalDur),
    "S openDur " + String(openDur),
    "S meanDur " + String(mean),
    "S medianDur " + String(medianOf(durs)),
    "S days " + String(usedDays),
    "S busiest " + String(busiestDay(store)),
  ];
}

module.exports = { medianOf, busiestDay, stats };
