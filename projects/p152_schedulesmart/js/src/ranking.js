"use strict";

const query = require("./query");
const { DAY_CAPACITY, HORIZON_DAYS } = require("./store");

const DURATION_LIMIT = 1440;

function compositeScore(task) {
  const urgency = HORIZON_DAYS - task.deadline;
  const room = DURATION_LIMIT - task.dur;
  return task.prio * 100000 + urgency * 100 + room;
}

function compareUrgency(first, second) {
  if (first.deadline !== second.deadline) {
    return first.deadline - second.deadline;
  }
  if (first.prio !== second.prio) {
    return second.prio - first.prio;
  }
  if (first.tid < second.tid) {
    return -1;
  }
  if (first.tid > second.tid) {
    return 1;
  }
  return 0;
}

function ranked(items, limit) {
  const scored = [];
  for (let i = 0; i < items.length; i += 1) {
    const task = items[i];
    scored.push({ score: compositeScore(task), tid: task.tid });
  }
  scored.sort((first, second) => {
    if (first.score !== second.score) {
      return second.score - first.score;
    }
    if (first.tid < second.tid) {
      return -1;
    }
    if (first.tid > second.tid) {
      return 1;
    }
    return 0;
  });
  return scored.slice(0, limit);
}

function compareSlot(first, second) {
  if (first.day !== second.day) {
    return first.day - second.day;
  }
  if (first.start !== second.start) {
    return first.start - second.start;
  }
  if (first.tid < second.tid) {
    return -1;
  }
  return first.tid > second.tid ? 1 : 0;
}

function plan(items, capacity) {
  const cap = capacity === undefined ? DAY_CAPACITY : capacity;
  const candidates = items.slice();
  candidates.sort(compareUrgency);
  const used = [];
  for (let day = 0; day <= HORIZON_DAYS + 1; day += 1) {
    used.push(0);
  }
  const assignments = [];
  const late = [];
  for (let i = 0; i < candidates.length; i += 1) {
    const task = candidates[i];
    const day = query.nextFreeDay(used, task.deadline, task.dur, cap);
    if (day === 0) {
      late.push(task);
      continue;
    }
    const start = used[day] + 1;
    const end = start + task.dur - 1;
    used[day] += task.dur;
    assignments.push({ day: day, start: start, end: end, tid: task.tid });
  }
  assignments.sort(compareSlot);
  late.sort((first, second) => {
    if (first.deadline !== second.deadline) {
      return first.deadline - second.deadline;
    }
    if (first.tid < second.tid) {
      return -1;
    }
    return first.tid > second.tid ? 1 : 0;
  });
  let usedDays = 0;
  for (let day = 1; day <= HORIZON_DAYS; day += 1) {
    if (used[day] > 0) {
      usedDays += 1;
    }
  }
  return { assignments: assignments, late: late, usedDays: usedDays };
}

module.exports = { compositeScore, compareUrgency, ranked, plan };
