"use strict";

const history = require("./history");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function addTask(state, tokens) {
  if (tokens.length !== 6 || !parser.validTaskArgs(tokens.slice(1))) {
    return ["ERR ARG"];
  }
  const id = tokens[1];
  if (store.findTask(state, id) !== null) {
    return ["ERR DUP_ID"];
  }
  if (state.tasks.length >= store.CAPACITY) {
    return ["ERR CAPACITY"];
  }
  const task = store.newTask(id, tokens[2], parser.parseInteger(tokens[3]),
    parser.parseInteger(tokens[4]), parser.parseInteger(tokens[5]));
  history.record(state, "ADD");
  store.insertTask(state, task);
  return ["OK ADD " + id];
}

function updateTask(state, tokens) {
  if (tokens.length !== 5) {
    return ["ERR ARG"];
  }
  const priority = parser.parseUint(tokens[2], 1, 5);
  const duration = parser.parseUint(tokens[3], 1, 1440);
  const deadline = parser.parseUint(tokens[4], 0, 100000);
  if (!parser.validId(tokens[1]) ||
      priority === null || duration === null || deadline === null) {
    return ["ERR ARG"];
  }
  const task = store.findTask(state, tokens[1]);
  if (task === null) {
    return ["ERR NOT_FOUND"];
  }
  if (task.status !== 0) {
    return ["ERR STATE"];
  }
  history.record(state, "UPDATE");
  task.priority = priority;
  task.duration = duration;
  task.deadline = deadline;
  task.start = -1;
  task.end = -1;
  return ["OK UPDATE " + tokens[1]];
}

function deleteTask(state, tokens) {
  if (tokens.length !== 2 || !parser.validId(tokens[1])) {
    return ["ERR ARG"];
  }
  const task = store.findTask(state, tokens[1]);
  if (task === null) {
    return ["ERR NOT_FOUND"];
  }
  history.record(state, "DELETE");
  store.removeTask(state, tokens[1]);
  return ["OK DELETE " + tokens[1]];
}

function completeTask(state, tokens) {
  if (tokens.length !== 2 || !parser.validId(tokens[1])) {
    return ["ERR ARG"];
  }
  const task = store.findTask(state, tokens[1]);
  if (task === null) {
    return ["ERR NOT_FOUND"];
  }
  if (task.status !== 0) {
    return ["ERR STATE"];
  }
  history.record(state, "COMPLETE");
  task.status = 1;
  task.start = -1;
  task.end = -1;
  return ["OK COMPLETE " + tokens[1]];
}

function planDay(state, tokens) {
  const slotRange = parser.parseWindow(tokens);
  if (slotRange === null) {
    return ["ERR ARG"];
  }
  history.record(state, "PLAN");
  store.clearSchedule(state);
  let cursor = slotRange.start;
  let placed = 0;
  let used = 0;
  const lines = [];
  const ordered = query.scheduleOrder(state);
  for (let index = 0; index < ordered.length; index += 1) {
    const task = ordered[index];
    const blockEnd = cursor + task.duration;
    if (blockEnd > slotRange.end) {
      continue;
    }
    task.start = cursor;
    task.end = blockEnd;
    lines.push("SLOT " + task.id + " " + cursor + " " + blockEnd);
    cursor = blockEnd;
    placed += 1;
    used += task.duration;
  }
  state.lastStart = slotRange.start;
  state.lastEnd = slotRange.end;
  state.lastUsed = used;
  state.hasPlan = true;
  return ["PLAN " + placed + " " + used].concat(lines);
}

module.exports = {
  addTask: addTask,
  updateTask: updateTask,
  deleteTask: deleteTask,
  completeTask: completeTask,
  planDay: planDay,
};
