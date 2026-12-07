"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function validMetrics(args) {
  const dur = parser.parseInteger(args[1]);
  const prio = parser.parseInteger(args[2]);
  const deadline = parser.parseInteger(args[3]);
  if (!parser.inRange(dur, 1, 10000)) {
    return null;
  }
  if (!parser.inRange(prio, 1, 5)) {
    return null;
  }
  if (!parser.inRange(deadline, 0, 1000000)) {
    return null;
  }
  return [dur, prio, deadline];
}

function doAdd(state, args) {
  if (args.length !== 4) {
    return "BAD_ARGS";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "BAD_ARGS";
  }
  const metrics = validMetrics(args);
  if (metrics === null) {
    return "BAD_ARGS";
  }
  if (store.findIndex(state, id) >= 0) {
    return "DUP_ID";
  }
  if (store.count(state) >= store.MAX_TASKS) {
    return "FULL";
  }
  history.push(state, store.snapshot(state));
  const task = store.makeTask(id, metrics[0], metrics[1], metrics[2]);
  store.appendTask(state, task);
  return null;
}

function doUpd(state, args) {
  if (args.length !== 4) {
    return "BAD_ARGS";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "BAD_ARGS";
  }
  const metrics = validMetrics(args);
  if (metrics === null) {
    return "BAD_ARGS";
  }
  const index = store.findIndex(state, id);
  if (index < 0) {
    return "NO_ID";
  }
  history.push(state, store.snapshot(state));
  const task = store.at(state, index);
  task.dur = metrics[0];
  task.prio = metrics[1];
  task.deadline = metrics[2];
  task.status = store.STATUS_PENDING;
  task.start = -1;
  task.end = -1;
  task.progress = 0;
  return null;
}

function doDel(state, args) {
  if (args.length !== 1) {
    return "BAD_ARGS";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "BAD_ARGS";
  }
  const index = store.findIndex(state, id);
  if (index < 0) {
    return "NO_ID";
  }
  history.push(state, store.snapshot(state));
  store.removeAt(state, index);
  return null;
}

function overlaps(state, skip, start, end) {
  const tasks = state.tasks;
  let index = 0;
  while (index < tasks.length) {
    if (index !== skip) {
      const task = tasks[index];
      if (task.status === store.STATUS_PLANNED) {
        if (start < task.end && task.start < end) {
          return true;
        }
      }
    }
    index += 1;
  }
  return false;
}

function doPlan(state, args) {
  if (args.length !== 2) {
    return "BAD_ARGS";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "BAD_ARGS";
  }
  const start = parser.parseInteger(args[1]);
  if (!parser.inRange(start, 0, 1000000)) {
    return "BAD_ARGS";
  }
  const index = store.findIndex(state, id);
  if (index < 0) {
    return "NO_ID";
  }
  const task = store.at(state, index);
  if (task.status === store.STATUS_DONE) {
    return "STATE";
  }
  const end = start + task.dur;
  if (overlaps(state, index, start, end)) {
    return "CONFLICT";
  }
  history.push(state, store.snapshot(state));
  task.status = store.STATUS_PLANNED;
  task.start = start;
  task.end = end;
  task.progress = 0;
  return null;
}

function doDone(state, args) {
  if (args.length !== 1) {
    return "BAD_ARGS";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "BAD_ARGS";
  }
  const index = store.findIndex(state, id);
  if (index < 0) {
    return "NO_ID";
  }
  const task = store.at(state, index);
  if (task.status !== store.STATUS_PLANNED) {
    return "STATE";
  }
  history.push(state, store.snapshot(state));
  task.status = store.STATUS_DONE;
  task.progress = 100;
  return null;
}

module.exports = {
  validMetrics,
  doAdd,
  doUpd,
  doDel,
  overlaps,
  doPlan,
  doDone,
};
