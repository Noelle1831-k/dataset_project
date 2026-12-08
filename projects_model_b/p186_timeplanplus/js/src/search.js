"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const QUERY_FIELDS = ["state", "sort", "limit"];
const STATES = ["all", "open", "done"];
const SORTS = ["deadline", "priority", "ratio", "id"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compareNumber(left, right) {
  return left - right;
}

function deadlineOrder(left, right) {
  const byDeadline = compareNumber(left.deadline, right.deadline);
  if (byDeadline !== 0) {
    return byDeadline;
  }
  const byPriority = compareNumber(left.priority, right.priority);
  if (byPriority !== 0) {
    return byPriority;
  }
  return compareText(left.id, right.id);
}

function priorityOrder(left, right) {
  const byPriority = compareNumber(left.priority, right.priority);
  if (byPriority !== 0) {
    return byPriority;
  }
  const byDeadline = compareNumber(left.deadline, right.deadline);
  if (byDeadline !== 0) {
    return byDeadline;
  }
  return compareText(left.id, right.id);
}

function ratioOrder(left, right) {
  const byRatio = compareNumber(domain.taskRatioBp(right), domain.taskRatioBp(left));
  if (byRatio !== 0) {
    return byRatio;
  }
  return compareText(left.id, right.id);
}

function idOrder(left, right) {
  return compareText(left.id, right.id);
}

function query(registry, pairs) {
  if (!lexer.hasKeys(pairs, QUERY_FIELDS, QUERY_FIELDS)) {
    return ["ERR SYNTAX"];
  }
  const state = pairs.state;
  const sortKey = pairs.sort;
  const limit = lexer.toInt(pairs.limit, 0, 100);
  if (STATES.indexOf(state) === -1 || SORTS.indexOf(sortKey) === -1 || limit === null) {
    return ["ERR BAD_ARG"];
  }
  const rows = [];
  for (const task of registry.taskList()) {
    const status = domain.taskStatus(task);
    if (state === "all" || (state === "open" && status === domain.OPEN) ||
        (state === "done" && status === domain.DONE)) {
      rows.push(task);
    }
  }
  if (sortKey === "deadline") {
    rows.sort(deadlineOrder);
  } else if (sortKey === "priority") {
    rows.sort(priorityOrder);
  } else if (sortKey === "ratio") {
    rows.sort(ratioOrder);
  } else {
    rows.sort(idOrder);
  }
  const shown = limit === 0 ? rows : rows.slice(0, limit);
  const lines = ["RESULT count=" + rows.length];
  for (const task of shown) {
    lines.push("ROW " + task.id + " " + task.title + " p=" + task.priority +
      " due=" + task.deadline + " done=" + task.done + " est=" + task.estimate +
      " bp=" + domain.taskRatioBp(task) + " state=" + domain.taskStatus(task));
  }
  return lines;
}

module.exports = { query, compareText, compareNumber };
