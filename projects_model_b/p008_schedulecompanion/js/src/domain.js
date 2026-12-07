"use strict";

const LIMITS = Object.freeze({
  priMin: 1,
  priMax: 5,
  durMin: 5,
  durMax: 480,
  dueMin: 0,
  dueMax: 365,
  tagMax: 12,
  idMax: 16,
});

const BANDS = Object.freeze({
  now: "NOW",
  soon: "SOON",
  near: "NEAR",
  later: "LATER",
});

function createTask(tid, pri, dur, due, tag) {
  return { tid, pri, dur, due, tag };
}

function taskScore(task) {
  const urgency = Math.max(0, 50 - task.due) * 4;
  const compact = Math.max(0, 60 - task.dur);
  return task.pri * 200 + urgency + compact;
}

function taskBand(task) {
  if (task.due <= 0) {
    return BANDS.now;
  }
  if (task.due <= 3) {
    return BANDS.soon;
  }
  if (task.due <= 10) {
    return BANDS.near;
  }
  return BANDS.later;
}

function compareTasks(left, right) {
  const scoreGap = taskScore(right) - taskScore(left);
  if (scoreGap !== 0) {
    return scoreGap;
  }
  if (left.due !== right.due) {
    return left.due - right.due;
  }
  if (left.dur !== right.dur) {
    return left.dur - right.dur;
  }
  return left.tid < right.tid ? -1 : left.tid > right.tid ? 1 : 0;
}

function cloneTask(task) {
  return createTask(task.tid, task.pri, task.dur, task.due, task.tag);
}

function fieldError(name, value, lo, hi) {
  if (typeof value !== "number" || !Number.isInteger(value)) {
    return "type " + name;
  }
  if (value < lo || value > hi) {
    return "range " + name;
  }
  return "";
}

function checkInvariants(task) {
  const checks = [
    ["pri", task.pri, LIMITS.priMin, LIMITS.priMax],
    ["dur", task.dur, LIMITS.durMin, LIMITS.durMax],
    ["due", task.due, LIMITS.dueMin, LIMITS.dueMax],
  ];
  for (const check of checks) {
    const detail = fieldError(check[0], check[1], check[2], check[3]);
    if (detail !== "") {
      return detail;
    }
  }
  const idPattern = new RegExp("^[A-Za-z0-9]{1," + LIMITS.idMax + "}$");
  const tagPattern = new RegExp("^[A-Za-z0-9]{1," + LIMITS.tagMax + "}$");
  if (typeof task.tid !== "string" || !idPattern.test(task.tid)) {
    return "word id";
  }
  if (typeof task.tag !== "string" || !tagPattern.test(task.tag)) {
    return "word tag";
  }
  return "";
}

function bandCounts(tasks) {
  const counts = { NOW: 0, SOON: 0, NEAR: 0, LATER: 0 };
  for (const task of tasks) {
    counts[taskBand(task)] += 1;
  }
  return counts;
}

module.exports = {
  LIMITS,
  BANDS,
  createTask,
  taskScore,
  taskBand,
  compareTasks,
  cloneTask,
  checkInvariants,
  bandCounts,
};
