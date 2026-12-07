"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function fail(line) {
  return { ok: false, tasks: [], line: line };
}

function selectTasks(store, args) {
  if (args.length === 0) {
    return fail("ERR ARGS");
  }
  const mode = args[0];
  if (mode === "ALL" && args.length === 1) {
    return { ok: true, tasks: store.ordered(), line: "" };
  }
  if (mode === "RUNNING" && args.length === 1) {
    const running = store.ordered().filter((task) => task.since >= 0);
    return { ok: true, tasks: running, line: "" };
  }
  if (mode === "NAME" && args.length === 2) {
    const picked = store.ordered().filter((task) => task.name.indexOf(args[1]) >= 0);
    return { ok: true, tasks: picked, line: "" };
  }
  if (mode === "OVER" && args.length === 2) {
    const limit = parser.parseRange(args[1], 0, 10000);
    if (!limit.ok) {
      return fail(limit.error);
    }
    const picked = store.ordered().filter((task) =>
      task.budget > 0 && storeModule.usageBps(task) >= limit.value);
    return { ok: true, tasks: picked, line: "" };
  }
  return fail("ERR ARGS");
}

function renderRows(tasks) {
  const lines = [];
  for (let index = 0; index < tasks.length; index += 1) {
    const task = tasks[index];
    const state = task.since >= 0 ? "R" : "S";
    const parts = ["T", task.tid, task.name, task.elapsed, storeModule.usageBps(task), state];
    lines.push(parts.join(" "));
  }
  lines.push("END " + tasks.length);
  return lines;
}

function runQuery(store, args) {
  const result = selectTasks(store, args);
  if (!result.ok) {
    return { ok: false, line: result.line };
  }
  return { ok: true, line: renderRows(result.tasks).join("\n") };
}

module.exports = {
  selectTasks: selectTasks,
  renderRows: renderRows,
  runQuery: runQuery
};
