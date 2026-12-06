"use strict";

const store = require("./store");

function filterTasks(state, status) {
  const selected = [];
  for (const task of state.tasks) {
    if (status === "ALL" || task.status === status.toLowerCase()) {
      selected.push(task);
    }
  }
  return selected;
}

function isEligible(state, emp, task) {
  if (emp.skill !== task.skill) {
    return false;
  }
  return store.empLoad(state, emp.id) + task.effort <= emp.capacity;
}

function skillCandidates(state, task) {
  const candidates = [];
  for (const emp of state.emps) {
    if (isEligible(state, emp, task)) {
      candidates.push(emp);
    }
  }
  return candidates;
}

function cmdList(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const status = args[0];
  if (!["ALL", "ACTIVE", "PENDING", "DONE"].includes(status)) {
    return ["ERR ARG"];
  }
  const rows = ["LIST " + status];
  const selected = filterTasks(state, status);
  for (const task of selected) {
    rows.push(
      "TASK " +
        String(task.id) +
        " " +
        task.project +
        " " +
        task.skill +
        " " +
        String(task.effort) +
        " " +
        String(task.priority) +
        " " +
        task.status +
        " " +
        String(task.emp)
    );
  }
  rows.push("END " + String(selected.length));
  return rows;
}

module.exports = { filterTasks, isEligible, skillCandidates, cmdList };
