"use strict";

const store = require("./store");
const parser = require("./parser");

function compareTasks(left, right) {
  if (left.priority !== right.priority) {
    return left.priority - right.priority;
  }
  if (left.deadline !== right.deadline) {
    return left.deadline - right.deadline;
  }
  return left.id - right.id;
}

function candidates(state, memberFilter) {
  const result = [];
  for (let index = 0; index < state.tasks.length; index += 1) {
    const task = state.tasks[index];
    if (store.statusOf(task) === store.STATUS_DONE) {
      continue;
    }
    if (memberFilter !== "ALL" && task.assignee !== memberFilter) {
      continue;
    }
    result.push(task);
  }
  return result;
}

function scoreOf(task) {
  return (6 - task.priority) * 1000 - task.deadline;
}

function rank(state, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const [limit, limitError] = parser.parseDomain(tokens[1], 1, 1000);
  if (limitError !== null) {
    return [limitError];
  }
  const isAll = tokens[2].toUpperCase() === "ALL";
  if (!isAll && !parser.isWord(tokens[2])) {
    return ["ERR ARG"];
  }
  const items = candidates(state, isAll ? "ALL" : tokens[2]);
  items.sort(compareTasks);
  const selected = items.slice(0, limit);
  const rows = selected.map((task, index) => {
    return "R " + (index + 1) + " " + task.id + " " + scoreOf(task);
  });
  return ["RANK " + rows.length].concat(rows);
}

module.exports = { compareTasks, candidates, scoreOf, rank };
