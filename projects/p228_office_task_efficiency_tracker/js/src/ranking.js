"use strict";

const parser = require("./parser");
const store = require("./store");

const SCORE_SCALE = 1000;
const LATE_PENALTY = 50;
const MAX_RANK = 512;

function scoreOf(task) {
  let denom = task.estimate * 2;
  if (task.spent > 0) {
    denom = task.spent;
  }
  if (denom <= 0) {
    return 0;
  }
  let raw = Math.floor((task.estimate * SCORE_SCALE) / denom);
  if (raw > SCORE_SCALE) {
    raw = SCORE_SCALE;
  }
  if (task.status === store.STATUS_DONE && task.isOverdue()) {
    raw -= (task.doneDay - task.deadline) * LATE_PENALTY;
  }
  if (raw < 0) {
    raw = 0;
  }
  return raw;
}

function compareRank(a, b) {
  const left = scoreOf(a);
  const right = scoreOf(b);
  if (left !== right) {
    return right - left;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function rankTasks(tasks, limit) {
  const ordered = tasks.slice();
  ordered.sort(compareRank);
  if (limit < ordered.length) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function runRank(storeObj, args) {
  if (args.length !== 1) {
    return { err: "ARG", lines: [] };
  }
  const limit = parser.parsePositive(args[0]);
  if (limit === null || limit > MAX_RANK) {
    return { err: "ARG", lines: [] };
  }
  const picked = rankTasks(storeObj.tasks, limit);
  const lines = ["RANK " + picked.length];
  let pos = 1;
  for (const task of picked) {
    lines.push("R " + pos + " " + task.tid + " " + scoreOf(task));
    pos += 1;
  }
  lines.push("END");
  return { err: null, lines: lines };
}

module.exports = {
  SCORE_SCALE,
  LATE_PENALTY,
  MAX_RANK,
  scoreOf,
  compareRank,
  rankTasks,
  runRank
};
