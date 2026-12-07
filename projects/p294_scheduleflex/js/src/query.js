"use strict";

function compareRows(a, b) {
  if (a.start !== b.start) {
    return a.start - b.start;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function rangeQuery(st, low, high) {
  const rows = [];
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      continue;
    }
    if (task.start >= low && task.start < high) {
      rows.push(task);
    }
  }
  rows.sort(compareRows);
  return rows;
}

function byStart(st) {
  const rows = [];
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      continue;
    }
    rows.push(task);
  }
  rows.sort(compareRows);
  return rows;
}

function scheduledTotal(st) {
  let total = 0;
  for (const task of st.tasks.values()) {
    if (task.start >= 0) {
      total += 1;
    }
  }
  return total;
}

function pendingTotal(st) {
  let total = 0;
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      total += 1;
    }
  }
  return total;
}

function overlapsAny(st, start, end) {
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      continue;
    }
    if (start < task.start + task.duration && task.start < end) {
      return task;
    }
  }
  return null;
}

module.exports = { rangeQuery, byStart, scheduledTotal, pendingTotal, overlapsAny };
