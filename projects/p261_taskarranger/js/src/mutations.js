"use strict";

const parser = require("./parser");
const { Task } = require("./store");

function doAdd(store, args) {
  if (args.length !== 6) {
    return "ARGS";
  }
  const [taskId, title, category, prioToken, durToken, startToken] = args;
  if (!parser.validId(taskId)) {
    return "ID";
  }
  if (store.find(taskId) !== null) {
    return "DUP";
  }
  if (!parser.validTitle(title)) {
    return "TITLE";
  }
  if (!parser.validCategory(category)) {
    return "CAT";
  }
  const priority = parser.parseInteger(prioToken);
  if (!parser.validPriority(priority)) {
    return "PRIO";
  }
  const duration = parser.parseInteger(durToken);
  if (!parser.validDuration(duration)) {
    return "DUR";
  }
  const start = parser.parseInteger(startToken);
  if (!parser.validStart(start) || !parser.validSpan(start, duration)) {
    return "START";
  }
  if (start >= 0 && store.overlaps(start, duration, null)) {
    return "OVERLAP";
  }
  store.add(new Task(taskId, title, category, priority, duration, start));
  return null;
}

function doUpdate(store, args) {
  if (args.length !== 4) {
    return "ARGS";
  }
  const [taskId, prioToken, durToken, startToken] = args;
  if (!parser.validId(taskId)) {
    return "ID";
  }
  const task = store.find(taskId);
  if (task === null) {
    return "NOID";
  }
  const priority = parser.parseInteger(prioToken);
  if (!parser.validPriority(priority)) {
    return "PRIO";
  }
  const duration = parser.parseInteger(durToken);
  if (!parser.validDuration(duration)) {
    return "DUR";
  }
  const start = parser.parseInteger(startToken);
  if (!parser.validStart(start) || !parser.validSpan(start, duration)) {
    return "START";
  }
  if (start >= 0 && store.overlaps(start, duration, taskId)) {
    return "OVERLAP";
  }
  task.priority = priority;
  task.duration = duration;
  task.start = start;
  return null;
}

function doDelete(store, args) {
  if (args.length !== 1) {
    return "ARGS";
  }
  const taskId = args[0];
  if (!parser.validId(taskId)) {
    return "ID";
  }
  if (store.find(taskId) === null) {
    return "NOID";
  }
  store.remove(taskId);
  return null;
}

function doSchedule(store, args) {
  if (args.length !== 2) {
    return "ARGS";
  }
  const [taskId, startToken] = args;
  if (!parser.validId(taskId)) {
    return "ID";
  }
  const task = store.find(taskId);
  if (task === null) {
    return "NOID";
  }
  const start = parser.parseInteger(startToken);
  if (!parser.validStart(start) || !parser.validSpan(start, task.duration)) {
    return "START";
  }
  if (start >= 0 && store.overlaps(start, task.duration, taskId)) {
    return "OVERLAP";
  }
  task.start = start;
  return null;
}

module.exports = { doAdd, doUpdate, doDelete, doSchedule };
