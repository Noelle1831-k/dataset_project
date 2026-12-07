"use strict";

const {
  CommandError,
  checkDay,
  checkPrio,
  checkSpan,
  checkStatus,
  parseInteger,
  requireId,
  validTitle,
} = require("./parser");
const { cloneTask, makeTask } = require("./store");

function addTask(store, history, args) {
  if (args.length !== 6) {
    throw new CommandError("E_ARG");
  }
  const taskId = requireId(args[0]);
  if (!validTitle(args[1])) {
    throw new CommandError("E_ARG");
  }
  if (store.has(taskId)) {
    throw new CommandError("E_DUP");
  }
  const day = checkDay(parseInteger(args[2]));
  const start = parseInteger(args[3]);
  const dur = parseInteger(args[4]);
  checkSpan(start, dur);
  const prio = checkPrio(parseInteger(args[5]));
  const task = makeTask(taskId, args[1], day, start, dur, prio);
  store.add(task);
  history.record("del", cloneTask(task));
  return "OK ADD " + taskId;
}

function candidate(task, field, value) {
  const edited = cloneTask(task);
  if (field === "TITLE") {
    if (!validTitle(value)) {
      throw new CommandError("E_ARG");
    }
    edited.title = value;
    return edited;
  }
  if (field === "STATUS") {
    edited.status = checkStatus(value);
    return edited;
  }
  if (field === "DAY") {
    edited.day = checkDay(parseInteger(value));
  } else if (field === "START") {
    edited.start = parseInteger(value);
  } else if (field === "DUR") {
    edited.dur = parseInteger(value);
  } else if (field === "PRIO") {
    edited.prio = checkPrio(parseInteger(value));
  } else {
    throw new CommandError("E_ARG");
  }
  checkSpan(edited.start, edited.dur);
  return edited;
}

function updateTask(store, history, args) {
  if (args.length !== 3) {
    throw new CommandError("E_ARG");
  }
  const taskId = requireId(args[0]);
  const task = store.get(taskId);
  if (task === null) {
    throw new CommandError("E_ID");
  }
  const field = args[1].toUpperCase();
  const edited = candidate(task, field, args[2]);
  const oldDay = task.day;
  const oldStart = task.start;
  history.record("restore", cloneTask(task));
  store.tasks.set(taskId, edited);
  if (oldDay !== edited.day || oldStart !== edited.start) {
    store.reindex(taskId, oldDay);
  }
  return "OK UPDATE " + taskId + " " + field;
}

function deleteTask(store, history, args) {
  if (args.length !== 1) {
    throw new CommandError("E_ARG");
  }
  const taskId = requireId(args[0]);
  const task = store.get(taskId);
  if (task === null) {
    throw new CommandError("E_ID");
  }
  history.record("restore", cloneTask(task));
  store.remove(taskId);
  return "OK DEL " + taskId;
}

module.exports = { addTask, updateTask, deleteTask };
