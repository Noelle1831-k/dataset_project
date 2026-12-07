"use strict";

const store = require("./store");
const ranking = require("./ranking");

function matchesTag(task, filter) {
  if (filter === "*") {
    return true;
  }
  return task.tag === filter;
}

function selectTasks(state, filter) {
  const picked = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (matchesTag(state.tasks[i], filter)) {
      picked.push(state.tasks[i]);
    }
  }
  return ranking.sortTasks(picked);
}

function listReport(state, filter) {
  const rows = selectTasks(state, filter);
  const lines = ["OK LIST " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const task = rows[i];
    lines.push("TASK " + task.id + " " + task.prio + " " + task.rem + " " +
      task.deadline + " " + task.tag + " " + task.state);
  }
  return lines;
}

function summarizeState(state, depth) {
  const active = store.activeTasks(state).length;
  return "OK STATE " + state.day + " " + state.capacity + " " + state.score + " " +
    state.used + " " + active + " " + depth;
}

module.exports = { matchesTag, selectTasks, listReport, summarizeState };
