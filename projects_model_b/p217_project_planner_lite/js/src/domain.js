"use strict";

const TODO = "TODO";
const DOING = "DOING";
const DONE = "DONE";
const BLOCKED = "BLOCKED";
const STATUSES = [TODO, DOING, DONE, BLOCKED];
const STATUS_BONUS = { TODO: 0, DOING: 40, DONE: 120, BLOCKED: -60 };
const TRANSITIONS = {
  TODO: ["DOING", "BLOCKED"],
  DOING: ["DONE", "BLOCKED", "TODO"],
  BLOCKED: ["TODO", "DOING"],
  DONE: ["TODO"],
};
const FIELDS = { prio: [0, 10], est: [1, 100], due: [0, 10000] };
const MAX_TASKS = 256;
const MAX_JOURNAL = 128;

function makeTask(id, title, prio, est, due) {
  return { id, title, prio, est, due, status: "TODO", rev: 1 };
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    prio: task.prio,
    est: task.est,
    due: task.due,
    status: task.status,
    rev: task.rev,
  };
}

function scoreOf(task) {
  return task.prio * 100 + task.est * 3 + STATUS_BONUS[task.status] - Math.floor(task.due / 10);
}

function isStatus(raw) {
  return STATUSES.includes(raw);
}

function canMove(src, dst) {
  const allowed = TRANSITIONS[src];
  return allowed !== undefined && allowed.includes(dst);
}

function isLate(task, tick) {
  return task.due <= tick && task.status !== "DONE";
}

function truncDiv(total, count) {
  if (count <= 0) {
    return 0;
  }
  const quotient = Math.floor(Math.abs(total) / count);
  return total >= 0 ? quotient : -quotient;
}

module.exports = {
  TODO, DOING, DONE, BLOCKED, STATUSES, STATUS_BONUS, TRANSITIONS, FIELDS, MAX_TASKS, MAX_JOURNAL,
  makeTask, cloneTask, scoreOf, isStatus, canMove, isLate, truncDiv,
};
