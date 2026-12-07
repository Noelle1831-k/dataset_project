"use strict";

const { parseInteger } = require("./parser");

const SCOPES = ["ALL", "PENDING", "ACTIVE", "DONE"];

function matches(task, scope, minimum) {
  if (task.priority < minimum) {
    return false;
  }
  if (scope === "ALL") {
    return true;
  }
  return task.status() === scope;
}

function listTasks(store, parts) {
  if (parts.length !== 2 && parts.length !== 3) {
    return "ERR ARGS";
  }
  const scope = parts[1];
  if (!SCOPES.includes(scope)) {
    return "ERR DOMAIN";
  }
  let minimum = 1;
  if (parts.length === 3) {
    try {
      minimum = parseInteger(parts[2]);
    } catch (error) {
      return "ERR NUM";
    }
    if (minimum < 1 || minimum > 5) {
      return "ERR DOMAIN";
    }
  }
  const chosen = [];
  for (const task of store.ordered()) {
    if (matches(task, scope, minimum)) {
      chosen.push(task);
    }
  }
  const lines = ["LIST " + chosen.length];
  for (const task of chosen) {
    lines.push("TASK " + task.taskId + " " + task.title + " " +
      task.priority + " " + task.duration + " " + task.deadline + " " +
      task.progress + " " + task.status());
  }
  return lines.join("\n");
}

module.exports = { listTasks };
