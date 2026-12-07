"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function fail(line) {
  return { ok: false, line: line };
}

function createTask(store, args) {
  if (args.length !== 3) {
    return fail("ERR ARGS");
  }
  const id = parser.parseId(args[0]);
  if (!id.ok) {
    return fail(id.error);
  }
  if (!parser.validName(args[1])) {
    return fail("ERR ARGS");
  }
  const budget = parser.parseRange(args[2], 0, parser.MAX_BUDGET);
  if (!budget.ok) {
    return fail(budget.error);
  }
  if (store.get(id.value) !== null) {
    return fail("ERR DUP");
  }
  store.add(new storeModule.Task(id.value, args[1], budget.value));
  return { ok: true, line: "OK TASK " + id.value + " " + args[1] + " " + budget.value };
}

function deleteTask(store, args) {
  if (args.length !== 1) {
    return fail("ERR ARGS");
  }
  const id = parser.parseId(args[0]);
  if (!id.ok) {
    return fail(id.error);
  }
  if (store.get(id.value) === null) {
    return fail("ERR MISSING");
  }
  store.remove(id.value);
  return { ok: true, line: "OK DEL " + id.value };
}

function startTimer(store, args) {
  if (args.length !== 2) {
    return fail("ERR ARGS");
  }
  const id = parser.parseId(args[0]);
  if (!id.ok) {
    return fail(id.error);
  }
  const stamp = parser.parseRange(args[1], 0, parser.MAX_BUDGET);
  if (!stamp.ok) {
    return fail(stamp.error);
  }
  const task = store.get(id.value);
  if (task === null) {
    return fail("ERR MISSING");
  }
  if (task.since >= 0) {
    return fail("ERR RUNNING");
  }
  task.since = stamp.value;
  return { ok: true, line: "OK START " + id.value };
}

function stopTimer(store, args) {
  if (args.length !== 2) {
    return fail("ERR ARGS");
  }
  const id = parser.parseId(args[0]);
  if (!id.ok) {
    return fail(id.error);
  }
  const stamp = parser.parseRange(args[1], 0, parser.MAX_BUDGET);
  if (!stamp.ok) {
    return fail(stamp.error);
  }
  const task = store.get(id.value);
  if (task === null) {
    return fail("ERR MISSING");
  }
  if (task.since < 0) {
    return fail("ERR NOTRUNNING");
  }
  if (stamp.value < task.since) {
    return fail("ERR TIME");
  }
  task.elapsed += stamp.value - task.since;
  task.since = -1;
  return { ok: true, line: "OK STOP " + id.value + " " + task.elapsed };
}

function addAlarm(store, args) {
  if (args.length !== 2) {
    return fail("ERR ARGS");
  }
  const id = parser.parseId(args[0]);
  if (!id.ok) {
    return fail(id.error);
  }
  const at = parser.parseRange(args[1], 0, parser.MAX_BUDGET);
  if (!at.ok) {
    return fail(at.error);
  }
  const task = store.get(id.value);
  if (task === null) {
    return fail("ERR MISSING");
  }
  if (task.alarms.includes(at.value)) {
    return fail("ERR DUP");
  }
  if (task.alarms.length >= storeModule.MAX_ALARMS) {
    return fail("ERR LIMIT");
  }
  task.alarms.push(at.value);
  task.alarms.sort((left, right) => left - right);
  return { ok: true, line: "OK ALARM " + id.value + " " + at.value };
}

module.exports = {
  createTask: createTask,
  deleteTask: deleteTask,
  startTimer: startTimer,
  stopTimer: stopTimer,
  addAlarm: addAlarm
};
