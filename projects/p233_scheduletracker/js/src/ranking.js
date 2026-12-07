"use strict";

const { CommandError, checkDay, parseInteger } = require("./parser");
const { taskEnd } = require("./store");

function scoreOf(task) {
  return task.prio * 10 + Math.floor(task.dur / 30);
}

function compareRank(a, b) {
  const sa = scoreOf(a);
  const sb = scoreOf(b);
  if (sa !== sb) {
    return sb - sa;
  }
  if (a.dur !== b.dur) {
    return b.dur - a.dur;
  }
  if (a.id < b.id) {
    return -1;
  }
  return a.id > b.id ? 1 : 0;
}

function rankTop(store, args) {
  if (args.length < 1 || args.length > 2) {
    throw new CommandError("E_ARG");
  }
  const limit = parseInteger(args[0]);
  if (limit < 0) {
    throw new CommandError("E_DOMAIN");
  }
  let day = null;
  if (args.length === 2) {
    day = checkDay(parseInteger(args[1]));
  }
  const pool = [];
  for (const taskId of store.ids()) {
    const task = store.get(taskId);
    if (day !== null && task.day !== day) {
      continue;
    }
    pool.push(task);
  }
  pool.sort(compareRank);
  const lines = [];
  let emitted = 0;
  let position = 1;
  while (emitted < limit && emitted < pool.length) {
    const task = pool[emitted];
    lines.push("K " + String(position) + " " + task.id + " " + String(scoreOf(task)));
    position += 1;
    emitted += 1;
  }
  lines.push("N " + String(emitted));
  return lines;
}

function comparePlan(a, b) {
  const ea = taskEnd(a);
  const eb = taskEnd(b);
  if (ea !== eb) {
    return ea - eb;
  }
  if (a.start !== b.start) {
    return a.start - b.start;
  }
  if (a.id < b.id) {
    return -1;
  }
  return a.id > b.id ? 1 : 0;
}

function planDay(store, args) {
  if (args.length !== 1) {
    throw new CommandError("E_ARG");
  }
  const day = checkDay(parseInteger(args[0]));
  const candidates = [];
  for (const task of store.dayTasks(day)) {
    if (task.status !== "OPEN") {
      continue;
    }
    candidates.push(task);
  }
  candidates.sort(comparePlan);
  const chosen = [];
  let lastEnd = -1;
  for (const task of candidates) {
    if (task.start < lastEnd) {
      continue;
    }
    chosen.push(task);
    lastEnd = taskEnd(task);
  }
  chosen.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  const lines = [];
  let total = 0;
  for (const task of chosen) {
    lines.push("G " + task.id + " " + String(task.start) + " " + String(taskEnd(task)));
    total += task.dur;
  }
  lines.push("P " + String(chosen.length) + " " + String(total));
  return lines;
}

module.exports = { scoreOf, rankTop, planDay };
