"use strict";

const { taskStatus } = require("./store");

const BUCKET = 120;
const BUCKETS = 12;

function averageHundredths(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor((total * 100 + Math.floor(count / 2)) / count);
}

function formatAverage(total, count) {
  const value = averageHundredths(total, count);
  const whole = Math.floor(value / 100);
  const cents = (value % 100).toString().padStart(2, "0");
  return `${whole}.${cents}`;
}

function loadBuckets(tasks) {
  const counts = [];
  for (let i = 0; i < BUCKETS; i += 1) {
    counts.push(0);
  }
  for (const task of tasks) {
    if (task.slot <= 0) {
      continue;
    }
    let idx = Math.floor(task.slot / BUCKET);
    if (idx >= BUCKETS) {
      idx = BUCKETS - 1;
    }
    counts[idx] += 1;
  }
  return counts;
}

function busiest(counts) {
  let best = 0;
  let idx = -1;
  for (let i = 0; i < counts.length; i += 1) {
    if (counts[i] > best) {
      best = counts[i];
      idx = i;
    }
  }
  return { minute: idx >= 0 ? idx * BUCKET : 0, best };
}

function doStats(store, args, emit) {
  if (args.length !== 0) {
    emit("ERR ARGS");
    return;
  }
  const tasks = store.ordered();
  let totalPriority = 0;
  let totalProgress = 0;
  let totalDuration = 0;
  let allocated = 0;
  const counts = { plan: 0, active: 0, progressing: 0, done: 0 };
  for (const task of tasks) {
    totalPriority += task.priority;
    totalProgress += task.progress;
    totalDuration += task.duration;
    counts[taskStatus(task)] += 1;
    if (task.slot > 0) {
      allocated += 1;
    }
  }
  emit(`STATS ${store.size()} ${formatAverage(totalPriority, tasks.length)} ${formatAverage(totalProgress, tasks.length)} ${totalDuration} ${allocated}`);
  emit(`S plan=${counts.plan} active=${counts.active} progressing=${counts.progressing} done=${counts.done}`);
}

function doReport(store, args, emit) {
  if (args.length !== 0) {
    emit("ERR ARGS");
    return;
  }
  const counts = loadBuckets(store.ordered());
  emit(`REPORT ${counts.length}`);
  for (let i = 0; i < counts.length; i += 1) {
    emit(`LOAD ${i * BUCKET} ${counts[i]}`);
  }
  const top = busiest(counts);
  emit(`BUSIEST ${top.minute} ${top.best}`);
}

module.exports = {
  doStats, doReport, averageHundredths, formatAverage, loadBuckets, busiest,
};
