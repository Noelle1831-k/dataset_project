"use strict";

const query = require("./query");
const store = require("./store");

function durationStats(tasks) {
  const durations = [];
  for (let i = 0; i < tasks.length; i += 1) {
    durations.push(tasks[i].duration);
  }
  durations.sort(function (left, right) {
    return left - right;
  });
  return durations;
}

function medianOf(durations) {
  const n = durations.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return durations[Math.floor(n / 2)];
  }
  const left = durations[n / 2 - 1];
  const right = durations[n / 2];
  return Math.floor((left + right) / 2);
}

function busiestSlot(tasks) {
  const slots = [];
  for (let i = 0; i < tasks.length; i += 1) {
    slots.push(tasks[i].slot);
  }
  slots.sort(function (left, right) {
    return left - right;
  });
  let bestSlot = -1;
  let bestFreq = 0;
  let index = 0;
  while (index < slots.length) {
    const slot = slots[index];
    let run = 0;
    while (index < slots.length && slots[index] === slot) {
      run += 1;
      index += 1;
    }
    if (run > bestFreq) {
      bestFreq = run;
      bestSlot = slot;
    }
  }
  return { slot: bestSlot, freq: bestFreq };
}

function priorityHistogram(tasks) {
  const counts = [0, 0, 0, 0, 0];
  for (let i = 0; i < tasks.length; i += 1) {
    const level = tasks[i].priority;
    if (level >= 1 && level <= 5) {
      counts[level - 1] += 1;
    }
  }
  return counts;
}

function statsLines(db) {
  const tasks = store.allTasks(db);
  let total = 0;
  for (let i = 0; i < tasks.length; i += 1) {
    total += tasks[i].duration;
  }
  const lines = [];
  lines.push("STATS " + tasks.length);
  lines.push("TOTAL " + total);
  let mean = 0;
  if (tasks.length > 0) {
    mean = Math.floor(total / tasks.length);
  }
  lines.push("MEAN " + mean);
  const durations = durationStats(tasks);
  lines.push("MEDIAN " + medianOf(durations));
  let spread = 0;
  if (durations.length > 0) {
    spread = durations[durations.length - 1] - durations[0];
  }
  lines.push("SPREAD " + spread);
  const busiest = busiestSlot(tasks);
  lines.push("BUSIEST " + busiest.slot + " " + busiest.freq);
  lines.push("OVERLAP " + query.overlapPairs(db));
  lines.push("LOAD " + Math.floor((total * 10000) / 1440));
  const counts = priorityHistogram(tasks);
  lines.push("PRIORITY " + counts.join(" "));
  return lines;
}

module.exports = { durationStats, medianOf, busiestSlot, priorityHistogram, statsLines };
