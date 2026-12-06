"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function addTask(db, args) {
  if (args.length !== 5) {
    return "ARGS";
  }
  const taskId = args[0];
  const name = args[1];
  if (!parser.isId(taskId) || !parser.isName(name)) {
    return "ARG";
  }
  const priority = parser.parseRanged(args[2], 1, 5);
  const duration = parser.parseRanged(args[3], 1, 480);
  const slot = parser.parseRanged(args[4], 0, 1439);
  if (priority === null || duration === null || slot === null) {
    return "RANGE";
  }
  if (store.hasTask(db, taskId)) {
    return "DUPLICATE";
  }
  const task = store.makeTask(taskId, name, priority, duration, slot);
  if (!store.insertTask(db, task)) {
    return "FULL";
  }
  history.record(db, { kind: "ADD", id: taskId, prev: null });
  return null;
}

function updateTask(db, args) {
  if (args.length !== 4) {
    return "ARGS";
  }
  const taskId = args[0];
  if (!parser.isId(taskId)) {
    return "ARG";
  }
  const priority = parser.parseRanged(args[1], 1, 5);
  const duration = parser.parseRanged(args[2], 1, 480);
  const slot = parser.parseRanged(args[3], 0, 1439);
  if (priority === null || duration === null || slot === null) {
    return "RANGE";
  }
  const task = store.getTask(db, taskId);
  if (task === undefined) {
    return "NOENT";
  }
  const prev = { id: task.id, name: task.name, priority: task.priority, duration: task.duration, slot: task.slot };
  task.priority = priority;
  task.duration = duration;
  task.slot = slot;
  history.record(db, { kind: "UPDATE", id: taskId, prev: prev });
  return null;
}

function deleteTask(db, args) {
  if (args.length !== 1) {
    return "ARGS";
  }
  const taskId = args[0];
  if (!parser.isId(taskId)) {
    return "ARG";
  }
  const task = store.getTask(db, taskId);
  if (task === undefined) {
    return "NOENT";
  }
  const prev = { id: task.id, name: task.name, priority: task.priority, duration: task.duration, slot: task.slot };
  store.deleteTask(db, taskId);
  history.record(db, { kind: "DEL", id: taskId, prev: prev });
  return null;
}

module.exports = { addTask, updateTask, deleteTask };
