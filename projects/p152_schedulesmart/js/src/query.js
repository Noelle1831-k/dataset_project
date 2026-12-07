"use strict";

const HEAVY_MINUTES = 240;
const URGENT_PRIO = 4;

function sumDurations(items) {
  let total = 0;
  for (let i = 0; i < items.length; i += 1) {
    total += items[i].dur;
  }
  return total;
}

function sortedDurations(items) {
  const values = [];
  for (let i = 0; i < items.length; i += 1) {
    values.push(items[i].dur);
  }
  values.sort((a, b) => a - b);
  return values;
}

function priorityCounts(items) {
  const counts = [0, 0, 0, 0, 0];
  for (let i = 0; i < items.length; i += 1) {
    const level = items[i].prio;
    if (level < 1 || level > 5) {
      continue;
    }
    counts[level - 1] += 1;
  }
  return counts;
}

function tightestSlack(items) {
  let bestId = null;
  let bestSlack = 0;
  for (let i = 0; i < items.length; i += 1) {
    const task = items[i];
    const slack = task.deadline * 480 - task.dur;
    if (bestId === null || slack < bestSlack) {
      bestId = task.tid;
      bestSlack = slack;
    } else if (slack === bestSlack && task.tid < bestId) {
      bestId = task.tid;
    }
  }
  return { bestId: bestId, bestSlack: bestSlack };
}

function classifyLoad(items) {
  let heavy = 0;
  let urgent = 0;
  for (let i = 0; i < items.length; i += 1) {
    const task = items[i];
    if (task.dur >= HEAVY_MINUTES) {
      heavy += 1;
    }
    if (task.prio >= URGENT_PRIO) {
      urgent += 1;
    }
  }
  return { heavy: heavy, urgent: urgent };
}

function nextFreeDay(used, deadline, dur, capacity) {
  let day = 1;
  while (day <= deadline) {
    if (used[day] + dur <= capacity) {
      return day;
    }
    day += 1;
  }
  return 0;
}

module.exports = {
  HEAVY_MINUTES,
  URGENT_PRIO,
  sumDurations,
  sortedDurations,
  priorityCounts,
  tightestSlack,
  classifyLoad,
  nextFreeDay,
};
