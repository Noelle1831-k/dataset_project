"use strict";

const { parseBounded, validArity } = require("./parser");
const { Task, MAX_TASKS } = require("./store");

const DAY_LIMIT = 1000000000;
const UNIT_LIMIT = 1000000;

function cmdInit(store, history, tokens) {
  if (!validArity(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const today = parseBounded(tokens[1], 0, DAY_LIMIT);
  if (today === null) {
    return "ERR RANGE";
  }
  store.reset(today);
  history.clear();
  return "OK INIT " + today;
}

function cmdAdd(store, history, tokens) {
  if (!validArity(tokens, 5)) {
    return "ERR SYNTAX";
  }
  const tid = parseBounded(tokens[1], 1, 1000000);
  const deadline = parseBounded(tokens[2], 0, DAY_LIMIT);
  const priority = parseBounded(tokens[3], 1, 5);
  const effort = parseBounded(tokens[4], 1, UNIT_LIMIT);
  if (tid === null || deadline === null || priority === null || effort === null) {
    return "ERR RANGE";
  }
  if (store.get(tid) !== undefined) {
    return "ERR DUP_ID";
  }
  if (store.count() >= MAX_TASKS) {
    return "ERR CAPACITY";
  }
  history.record(store);
  store.insert(new Task(tid, deadline, priority, effort));
  return "OK ADD " + tid;
}

function cmdLog(store, history, tokens) {
  if (!validArity(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const tid = parseBounded(tokens[1], 1, 1000000);
  const units = parseBounded(tokens[2], 1, UNIT_LIMIT);
  if (tid === null || units === null) {
    return "ERR RANGE";
  }
  const task = store.get(tid);
  if (task === undefined) {
    return "ERR NO_TASK";
  }
  if (task.doneDay >= 0) {
    return "ERR ALREADY_DONE";
  }
  history.record(store);
  task.progress += units;
  if (task.progress >= task.effort) {
    task.progress = task.effort;
    task.doneDay = store.today;
  }
  return "OK LOG " + tid + " " + task.progress + " " + task.status(store.today);
}

function cmdDel(store, history, tokens) {
  if (!validArity(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const tid = parseBounded(tokens[1], 1, 1000000);
  if (tid === null) {
    return "ERR RANGE";
  }
  if (store.get(tid) === undefined) {
    return "ERR NO_TASK";
  }
  history.record(store);
  store.remove(tid);
  return "OK DEL " + tid;
}

function cmdDay(store, history, tokens) {
  if (!validArity(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const delta = parseBounded(tokens[1], 1, UNIT_LIMIT);
  if (delta === null || store.today + delta > DAY_LIMIT) {
    return "ERR RANGE";
  }
  history.record(store);
  store.today += delta;
  return "OK DAY " + store.today;
}

module.exports = { DAY_LIMIT, UNIT_LIMIT, cmdInit, cmdAdd, cmdLog, cmdDel, cmdDay };
