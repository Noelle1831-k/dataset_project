"use strict";

function overlaps(task, begin, end) {
  if (begin >= end) {
    return false;
  }
  return task.start < end && task.finish() > begin;
}

function selectTasks(store, begin, end, minPriority) {
  const chosen = [];
  for (const task of store.allTasks()) {
    if (!overlaps(task, begin, end)) {
      continue;
    }
    if (minPriority !== null && task.priority < minPriority) {
      continue;
    }
    chosen.push(task);
  }
  chosen.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.ident - b.ident;
  });
  return chosen;
}

function query(store, begin, end, minPriority) {
  const rows = selectTasks(store, begin, end, minPriority);
  const lines = ["RESULT " + rows.length];
  for (const task of rows) {
    lines.push("TASK " + task.ident + " " + task.title + " " +
      task.priority + " " + task.start + " " + task.duration + " " + task.tag);
  }
  return lines;
}

module.exports = { overlaps, selectTasks, query };
