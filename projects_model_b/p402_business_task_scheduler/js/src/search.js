"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function taskLine(task) {
  return `TASK id=${task.id} owner=${task.owner} priority=${task.priority} due=${task.due} ` +
    `effort=${task.effort} progress=${task.progress} status=${domain.taskStatus(task)}`;
}

function filterTasks(registry, values) {
  const err = lexer.requireKeys(values, [], ["owner", "status", "min_priority", "due_before"]);
  if (err) return { error: err, lines: [] };
  let owner = values.owner;
  let status = values.status;
  if (owner !== undefined) {
    owner = lexer.parseOwner(owner);
    if (owner === null) return { error: "RANGE", lines: [] };
  }
  if (status !== undefined) {
    status = lexer.parseStatus(status);
    if (status === null) return { error: "RANGE", lines: [] };
  }
  let minPriority = 1;
  let dueBefore = 365;
  if (values.min_priority !== undefined) {
    minPriority = lexer.parseInteger(values.min_priority, 1, 5);
    if (minPriority === null) return { error: "RANGE", lines: [] };
  }
  if (values.due_before !== undefined) {
    dueBefore = lexer.parseInteger(values.due_before, 1, 365);
    if (dueBefore === null) return { error: "RANGE", lines: [] };
  }
  const matches = registry.allTasks().filter((task) => {
    if (owner !== undefined && task.owner !== owner) return false;
    if (status !== undefined && domain.taskStatus(task) !== status) return false;
    if (task.priority < minPriority) return false;
    if (task.due > dueBefore) return false;
    return true;
  });
  matches.sort((left, right) => {
    if (left.priority !== right.priority) return right.priority - left.priority;
    if (left.due !== right.due) return left.due - right.due;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  const lines = [`FILTER count=${matches.length}`];
  for (const task of matches) lines.push(taskLine(task));
  return { error: "", lines };
}

module.exports = { filterTasks, taskLine };
