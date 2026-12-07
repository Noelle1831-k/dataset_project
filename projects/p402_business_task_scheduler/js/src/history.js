"use strict";

const store = require("./store");

const HISTORY_LIMIT = 500;

function record(state, entry) {
  const stack = state.history;
  stack.push(entry);
  let capped = false;
  while (stack.length > HISTORY_LIMIT) {
    stack.shift();
    state.dropped += 1;
    capped = true;
  }
  return capped;
}

function depth(state) {
  return state.history.length;
}

function undo(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return "ERR EMPTY";
  }
  const entry = stack.pop();
  const kind = entry[0];
  const taskId = entry[1];
  if (kind === "ADD") {
    const index = store.findIndex(state, taskId);
    if (index >= 0) {
      store.removeAt(state, index);
    }
    return "OK UNDO ADD " + taskId;
  }
  if (kind === "UPDATE") {
    const task = store.findTask(state, taskId);
    if (task !== null) {
      task.priority = entry[2];
      task.deadline = entry[3];
      task.effort = entry[4];
    }
    return "OK UNDO UPDATE " + taskId;
  }
  if (kind === "ASSIGN") {
    const task = store.findTask(state, taskId);
    if (task !== null) {
      task.assignee = entry[2];
    }
    return "OK UNDO ASSIGN " + taskId;
  }
  if (kind === "PROGRESS") {
    const task = store.findTask(state, taskId);
    if (task !== null) {
      task.progress = entry[2];
    }
    return "OK UNDO PROGRESS " + taskId;
  }
  if (kind === "DEL") {
    if (store.findTask(state, taskId) === null) {
      store.restore(state, entry[2]);
    }
    return "OK UNDO DEL " + taskId;
  }
  return "ERR SYNTAX";
}

module.exports = { HISTORY_LIMIT, record, depth, undo };
