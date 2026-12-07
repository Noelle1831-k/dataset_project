"use strict";

// Task entity factory, status constants and the integer score formula.

const STATUS_OPEN = "open";
const STATUS_DONE = "done";

const CATEGORIES = ["DEEP", "MEET", "ADMIN", "REVIEW", "OPS"];
const CATEGORY_RANK = { DEEP: 0, MEET: 1, ADMIN: 2, REVIEW: 3, OPS: 4 };

const FOCUS_DEFAULT = 8000;
const TIME_CAP = 15000;
const SCORE_CAP = 10000;
const LATE_STEP = 500;
const ALERT_FLOOR = 4000;

function createTask(tid, cat, est, due) {
  return {
    tid,
    cat,
    est,
    due,
    spent: 0,
    weighted: 0,
    logs: 0,
    status: STATUS_OPEN,
    doneAt: 0,
  };
}

function addTime(task, minutes, focus) {
  task.spent += minutes;
  task.weighted += minutes * focus;
  task.logs += 1;
  return task;
}

function focusAvg(task) {
  if (task.spent <= 0) return 0;
  return Math.floor(task.weighted / task.spent);
}

function timeBps(task) {
  if (task.est <= 0 || task.spent <= 0) return 0;
  const ratio = Math.floor((task.est * 10000) / task.spent);
  return ratio > TIME_CAP ? TIME_CAP : ratio;
}

function dueBps(task) {
  if (task.status !== STATUS_DONE) return 0;
  const late = task.doneAt - task.due;
  if (late <= 0) return 10000;
  const penalty = LATE_STEP * late;
  return penalty >= 10000 ? 0 : 10000 - penalty;
}

function taskScore(task) {
  if (task.status !== STATUS_DONE) return 0;
  const raw = Math.floor(
    (timeBps(task) * 5 + focusAvg(task) * 3 + dueBps(task) * 2) / 10,
  );
  return raw > SCORE_CAP ? SCORE_CAP : raw;
}

function captureTask(task) {
  return {
    tid: task.tid,
    cat: task.cat,
    est: task.est,
    due: task.due,
    spent: task.spent,
    weighted: task.weighted,
    logs: task.logs,
    status: task.status,
    doneAt: task.doneAt,
  };
}

function restoreTask(task, state) {
  task.tid = state.tid;
  task.cat = state.cat;
  task.est = state.est;
  task.due = state.due;
  task.spent = state.spent;
  task.weighted = state.weighted;
  task.logs = state.logs;
  task.status = state.status;
  task.doneAt = state.doneAt;
  return task;
}

function categoryOf(text) {
  const name = String(text).toUpperCase();
  return Object.prototype.hasOwnProperty.call(CATEGORY_RANK, name) ? name : null;
}

function alertFor(task) {
  if (taskScore(task) < ALERT_FLOOR) return `ALERT LOW score=${taskScore(task)}`;
  if (task.spent > task.est * 2) return `ALERT OVERSPEND spent=${task.spent}`;
  return null;
}

module.exports = {
  STATUS_OPEN,
  STATUS_DONE,
  CATEGORIES,
  CATEGORY_RANK,
  FOCUS_DEFAULT,
  TIME_CAP,
  SCORE_CAP,
  LATE_STEP,
  ALERT_FLOOR,
  createTask,
  addTime,
  focusAvg,
  timeBps,
  dueBps,
  taskScore,
  captureTask,
  restoreTask,
  categoryOf,
  alertFor,
};
