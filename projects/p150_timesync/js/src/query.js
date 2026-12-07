"use strict";

// Range scans, case-insensitive title search and row formatting.

const parser = require("./parser");
const store = require("./store");

const ERR_ARGS = "ERR ARGS";
const ERR_RANGE = "ERR RANGE";

function listOrder(tasks) {
  tasks.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    if (a.prio !== b.prio) {
      return b.prio - a.prio;
    }
    return a.tid - b.tid;
  });
  return tasks;
}

function rangeScan(st, lo, hi) {
  const rows = [];
  for (const task of st.values()) {
    if (task.start >= lo && task.start <= hi) {
      rows.push(task);
    }
  }
  return listOrder(rows);
}

function keywordScan(st, needle) {
  const rows = [];
  const want = needle.toLowerCase();
  for (const task of st.values()) {
    if (task.title.toLowerCase().indexOf(want) >= 0) {
      rows.push(task);
    }
  }
  return listOrder(rows);
}

function formatTask(task) {
  return [task.tid, task.prio, task.start, task.end(), task.title].join(" ");
}

function formatRows(tasks) {
  const lines = [];
  for (const task of tasks) {
    lines.push(formatTask(task));
  }
  return lines;
}

function parseWindow(parts) {
  let lo = null;
  let hi = null;
  if (parts.length >= 2) {
    lo = parser.parseIntStrict(parts[0]);
    hi = parser.parseIntStrict(parts[1]);
  }
  if (lo === null || hi === null) {
    return [ERR_ARGS, 0, 0];
  }
  if (lo < 0 || hi > store.DAY_MIN || lo > hi) {
    return [ERR_RANGE, 0, 0];
  }
  return [null, lo, hi];
}

module.exports = { listOrder, rangeScan, keywordScan, formatTask, formatRows, parseWindow };
