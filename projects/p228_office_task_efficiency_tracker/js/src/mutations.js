"use strict";

const parser = require("./parser");
const store = require("./store");

function applyAdd(storeObj, args) {
  if (args.length !== 5) {
    return { err: "ARG", lines: [] };
  }
  const tid = args[0];
  const name = args[1];
  const category = args[2];
  if (!parser.isWord(tid) || !parser.isWord(name) || !parser.isWord(category)) {
    return { err: "ARG", lines: [] };
  }
  const deadline = parser.parseNonNegative(args[3]);
  const estimate = parser.parsePositive(args[4]);
  if (deadline === null || estimate === null || estimate > 100000) {
    return { err: "ARG", lines: [] };
  }
  if (storeObj.has(tid)) {
    return { err: "DUP", lines: [] };
  }
  const task = new store.Task(tid, name, category, deadline, estimate);
  if (!storeObj.insert(task)) {
    return { err: "ARG", lines: [] };
  }
  return { err: null, lines: ["OK ADD " + tid] };
}

function applyLog(storeObj, args) {
  if (args.length !== 2) {
    return { err: "ARG", lines: [] };
  }
  const minutes = parser.parsePositive(args[1]);
  if (!parser.isWord(args[0]) || minutes === null || minutes > 100000) {
    return { err: "ARG", lines: [] };
  }
  const task = storeObj.find(args[0]);
  if (task === null) {
    return { err: "NOENT", lines: [] };
  }
  if (task.isFinished()) {
    return { err: "STATE", lines: [] };
  }
  task.spent += minutes;
  if (task.status === store.STATUS_OPEN) {
    task.status = store.STATUS_ACTIVE;
  }
  return { err: null, lines: ["OK LOG " + args[0] + " " + task.spent] };
}

function applyDone(storeObj, args) {
  if (args.length !== 2) {
    return { err: "ARG", lines: [] };
  }
  const day = parser.parseNonNegative(args[1]);
  if (!parser.isWord(args[0]) || day === null) {
    return { err: "ARG", lines: [] };
  }
  const task = storeObj.find(args[0]);
  if (task === null) {
    return { err: "NOENT", lines: [] };
  }
  if (task.isFinished()) {
    return { err: "STATE", lines: [] };
  }
  task.status = store.STATUS_DONE;
  task.doneDay = day;
  const late = task.isOverdue() ? 1 : 0;
  return { err: null, lines: ["OK DONE " + args[0] + " " + late] };
}

function applyDel(storeObj, args) {
  if (args.length !== 1 || !parser.isWord(args[0])) {
    return { err: "ARG", lines: [] };
  }
  if (!storeObj.has(args[0])) {
    return { err: "NOENT", lines: [] };
  }
  storeObj.remove(args[0]);
  return { err: null, lines: ["OK DEL " + args[0]] };
}

const HANDLERS = {
  ADD: applyAdd,
  LOG: applyLog,
  DONE: applyDone,
  DEL: applyDel
};

function applyMutation(storeObj, verb, args) {
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, verb)) {
    return { err: "CMD", lines: [] };
  }
  return HANDLERS[verb](storeObj, args);
}

module.exports = {
  applyMutation,
  applyAdd,
  applyLog,
  applyDone,
  applyDel
};
