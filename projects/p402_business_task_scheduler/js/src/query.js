"use strict";

const store = require("./store");
const parser = require("./parser");

function matches(task, statusFilter, memberFilter) {
  if (statusFilter !== "ALL" && store.statusOf(task) !== statusFilter) {
    return false;
  }
  if (memberFilter !== "ALL" && task.assignee !== memberFilter) {
    return false;
  }
  return true;
}

function resolveFilters(tokens) {
  if (tokens.length === 1) {
    return ["ALL", "ALL", null];
  }
  if (tokens.length !== 3) {
    return [null, null, "ERR SYNTAX"];
  }
  const statusFilter = parser.parseStatus(tokens[1]);
  if (statusFilter === null) {
    return [null, null, "ERR ARG"];
  }
  if (tokens[2].toUpperCase() === "ALL") {
    return [statusFilter, "ALL", null];
  }
  if (!parser.isWord(tokens[2])) {
    return [null, null, "ERR ARG"];
  }
  return [statusFilter, tokens[2], null];
}

function formatRow(task) {
  return (
    "T " +
    task.id +
    " " +
    task.title +
    " " +
    task.assignee +
    " " +
    task.priority +
    " " +
    task.deadline +
    " " +
    task.effort +
    " " +
    task.progress +
    " " +
    store.statusOf(task)
  );
}

function listTasks(state, tokens) {
  const [statusFilter, memberFilter, error] = resolveFilters(tokens);
  if (error !== null) {
    return [error];
  }
  const rows = [];
  for (let index = 0; index < state.tasks.length; index += 1) {
    const task = state.tasks[index];
    if (matches(task, statusFilter, memberFilter)) {
      rows.push(formatRow(task));
    }
  }
  return ["LIST " + rows.length].concat(rows);
}

module.exports = { matches, resolveFilters, formatRow, listTasks };
