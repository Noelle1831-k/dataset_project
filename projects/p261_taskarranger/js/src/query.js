"use strict";

const parser = require("./parser");

function compareListing(a, b) {
  const aScheduled = a.start >= 0;
  const bScheduled = b.start >= 0;
  if (aScheduled !== bScheduled) {
    return aScheduled ? -1 : 1;
  }
  if (aScheduled && a.start !== b.start) {
    return a.start - b.start;
  }
  if (a.taskId < b.taskId) {
    return -1;
  }
  if (a.taskId > b.taskId) {
    return 1;
  }
  return 0;
}

function select(store, category, minPriority, maxDuration) {
  const hits = [];
  const rows = store.ordered();
  for (let i = 0; i < rows.length; i += 1) {
    const task = rows[i];
    if (category !== "*" && task.category !== category) {
      continue;
    }
    if (task.priority < minPriority) {
      continue;
    }
    if (maxDuration > 0 && task.duration > maxDuration) {
      continue;
    }
    hits.push(task);
  }
  hits.sort(compareListing);
  return hits;
}

function parseFilter(args) {
  if (args.length !== 3) {
    return { error: "ARGS" };
  }
  const category = args[0];
  if (category !== "*" && !parser.validCategory(category)) {
    return { error: "CAT" };
  }
  const minPriority = parser.parseInteger(args[1]);
  if (minPriority === null || minPriority < 0 || minPriority > 5) {
    return { error: "PRIO" };
  }
  const maxDuration = parser.parseInteger(args[2]);
  if (maxDuration === null) {
    return { error: "DUR" };
  }
  if (maxDuration !== 0 && !parser.validDuration(maxDuration)) {
    return { error: "DUR" };
  }
  return {
    error: null,
    category,
    minPriority,
    maxDuration,
  };
}

function renderList(store, args) {
  const filter = parseFilter(args);
  if (filter.error !== null) {
    return ["ERR " + filter.error];
  }
  const hits = select(store, filter.category, filter.minPriority, filter.maxDuration);
  const lines = ["LIST " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i].render());
  }
  return lines;
}

module.exports = { compareListing, select, parseFilter, renderList };
