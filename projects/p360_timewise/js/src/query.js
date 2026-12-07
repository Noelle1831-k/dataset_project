// Filtered listing and range scans over the task store.
"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(task, status, low, high) {
  if (status !== "ALL" && task.status !== status) {
    return false;
  }
  if (task.priority < low || task.priority > high) {
    return false;
  }
  return true;
}

function filter_tasks(db, status, low, high) {
  const result = [];
  for (const taskId of store.sort_ids(db)) {
    const task = store.get_task(db, taskId);
    if (task === undefined) {
      continue;
    }
    if (matches(task, status, low, high)) {
      result.push(task);
    }
  }
  return result;
}

function handle_query(db, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const status = parser.parse_status(args[0]);
  const low = parser.parse_int(args[1]);
  const high = parser.parse_int(args[2]);
  if (status === null || !parser.in_range(low, 1, 5)) {
    return ["ERR ARG"];
  }
  if (!parser.in_range(high, 1, 5) || low > high) {
    return ["ERR ARG"];
  }
  const hits = filter_tasks(db, status, low, high);
  const lines = ["QUERY " + String(hits.length)];
  for (const task of hits) {
    const row = ["ITEM", String(task.id), String(task.priority)];
    row.push(String(task.duration));
    row.push(String(task.deadline));
    row.push(task.status);
    row.push(task.title);
    lines.push(row.join(" "));
  }
  return lines;
}

module.exports = {
  matches: matches,
  filter_tasks: filter_tasks,
  handle_query: handle_query,
};
