"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(task, project, statusFilter, minpri) {
  if (task.project !== project) {
    return false;
  }
  if (statusFilter !== null && task.status !== statusFilter) {
    return false;
  }
  if (minpri !== null && task.pri < minpri) {
    return false;
  }
  return true;
}

function select(project, statusFilter, minpri) {
  const rows = [];
  let idx = 0;
  while (idx < store.tasks.length) {
    const task = store.tasks[idx];
    if (matches(task, project, statusFilter, minpri)) {
      rows.push(task);
    }
    idx += 1;
  }
  rows.sort((a, b) => {
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function countByStatus(project, status) {
  let count = 0;
  for (let idx = 0; idx < store.tasks.length; idx += 1) {
    const task = store.tasks[idx];
    if (task.project === project && task.status === status) {
      count += 1;
    }
  }
  return count;
}

function formatRow(task) {
  const parts = [
    "ROW",
    task.id,
    task.project,
    String(task.pri),
    String(task.est),
    String(task.act),
    task.status,
    task.assignee,
    String(task.revs),
  ];
  return parts.join(" ");
}

function cmdList(toks) {
  if (toks.length < 2 || toks.length > 4) {
    return "ERR ARG";
  }
  const project = toks[1];
  if (!parser.validProject(project)) {
    return "ERR ARG";
  }
  let statusFilter = null;
  let minpri = null;
  if (toks.length >= 3) {
    if (!parser.validStatus(toks[2])) {
      return "ERR ARG";
    }
    statusFilter = toks[2];
  }
  if (toks.length === 4) {
    minpri = parser.parseRange(toks[3], 1, 5);
    if (minpri === null) {
      return "ERR ARG";
    }
  }
  if (!store.projectExists(project)) {
    return "ERR NOTFOUND";
  }
  const rows = select(project, statusFilter, minpri);
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatRow(rows[i]));
  }
  lines.push("END " + rows.length);
  return lines.join("\n");
}

module.exports = {
  matches,
  select,
  countByStatus,
  formatRow,
  cmdList,
};
