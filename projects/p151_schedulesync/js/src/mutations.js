"use strict";

const { Task } = require("./store");

function addTask(store, history, values) {
  if (store.has(values.ident)) {
    return ["ERR", "DUP_ID"];
  }
  const task = new Task(values.ident, values.title, values.priority,
    values.start, values.duration, values.tag);
  store.insert(task);
  history.record("ADD", task.ident, null, task);
  return ["OK", "ADD", task.ident];
}

function updateTask(store, history, values) {
  const old = store.get(values.ident);
  if (old === undefined) {
    return ["ERR", "NOT_FOUND"];
  }
  const fresh = new Task(old.ident, old.title, values.priority,
    values.start, values.duration, old.tag);
  store.replace(fresh);
  history.record("UPDATE", fresh.ident, old, fresh);
  return ["OK", "UPDATE", fresh.ident];
}

function deleteTask(store, history, ident) {
  const old = store.get(ident);
  if (old === undefined) {
    return ["ERR", "NOT_FOUND"];
  }
  store.remove(ident);
  history.record("DEL", ident, old, null);
  return ["OK", "DEL", ident];
}

function rollback(store, history) {
  const outcome = history.undo(store);
  if (outcome === null) {
    return ["ERR", "EMPTY"];
  }
  return ["OK", "UNDO", outcome[0], outcome[1]];
}

module.exports = { addTask, updateTask, deleteTask, rollback };
