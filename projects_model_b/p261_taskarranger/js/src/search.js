"use strict";

const { parseIntStrict } = require("./lexer");
const { parseCategory, parseStatus } = require("./domain");

function readFilter(fields) {
  const parsed = {};
  if (fields.category !== undefined) {
    parsed.category = parseCategory(fields.category);
  }
  if (fields.status !== undefined) {
    parsed.status = parseStatus(fields.status);
  }
  if (fields.minprio !== undefined) {
    parsed.minprio = parseIntStrict(fields.minprio, 0, 100);
  }
  return parsed;
}

function selectTasks(tasks, category, status, minprio) {
  const selected = [];
  for (const task of tasks) {
    if (category !== null && category !== undefined && task.category !== category) {
      continue;
    }
    if (status !== null && status !== undefined && task.status !== status) {
      continue;
    }
    if (minprio !== null && minprio !== undefined && task.priority < minprio) {
      continue;
    }
    selected.push(task);
  }
  selected.sort((left, right) => {
    return (right.priority - left.priority) || (left.deadline - right.deadline) ||
      (left.id - right.id);
  });
  return selected;
}

function renderTask(task) {
  return `TASK id=${task.id} title=${task.title} cat=${task.category} ` +
    `priority=${task.priority} duration=${task.duration} deadline=${task.deadline} ` +
    `status=${task.status} start=${task.start}`;
}

function filterLines(tasks, fields) {
  const parsed = readFilter(fields);
  const selected = selectTasks(tasks, parsed.category, parsed.status, parsed.minprio);
  const lines = [`COUNT ${selected.length}`];
  for (const task of selected) {
    lines.push(renderTask(task));
  }
  return lines;
}

module.exports = { readFilter, selectTasks, renderTask, filterLines };
